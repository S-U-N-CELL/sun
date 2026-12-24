#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

constexpr int kSize = 64;
constexpr int kSide = 8;
constexpr int kClasses = 10;

struct Sample {
    int label = -1;
    int id = 0;                        // CSV 行号，便于追溯
    array<double, kSize> pixel{};      // 统一归一化到 [0,1]
};

struct Neighbor {
    int id;
    int label;
    double dist;
};

struct Prediction {
    int label = -1;
    vector<Neighbor> neighbors;
    array<double, kClasses> score{};
    array<double, kClasses> distSum{};
    bool tie = false;
};

struct Metrics {
    int total = 0;
    int correct = 0;
    array<int, kClasses> actual{};
    array<int, kClasses> predicted{};
    array<array<int, kClasses>, kClasses> confusion{};  // [真实][预测]
    vector<int> wrongIds;                               // test 中的下标
};

struct LoadedData {
    vector<Sample> samples;
    double lo = numeric_limits<double>::infinity();
    double hi = -numeric_limits<double>::infinity();
};

enum class Metric { Euclid = 0, Manhattan = 1, Cosine = 2 };

string metricName(Metric m) {
    switch (m) {
    case Metric::Euclid:    return "欧氏距离";
    case Metric::Manhattan: return "曼哈顿距离";
    default:                return "余弦距离";
    }
}

// ---------- 1. 健壮读取 CSV（去 BOM/CR、跳过坏行、检查字段数与标签） ----------
bool loadCSV(const string& path, LoadedData& data) {
    ifstream fin(path);
    if (!fin) {
        cerr << "无法打开文件: " << path << "\n";
        return false;
    }
    string line;
    int lineNo = 0;
    while (getline(fin, line)) {
        ++lineNo;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (lineNo == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        if (line.find_first_not_of(" \t") == string::npos) continue;

        stringstream ss(line);
        string token;
        Sample s;
        s.id = lineNo;
        try {
            if (!getline(ss, token, ',')) throw runtime_error("缺少标签");
            size_t pos = 0;
            s.label = stoi(token, &pos);
            if (pos != token.size()) throw runtime_error("标签不是纯整数");
            if (s.label < 0 || s.label >= kClasses) throw runtime_error("标签超出 0~9");

            int n = 0;
            while (getline(ss, token, ',')) {
                if (n >= kSize) throw runtime_error("像素数超过 64");
                size_t p = 0;
                double v = stod(token, &p);
                if (p != token.size() || !isfinite(v) || v < 0)
                    throw runtime_error("像素值非法");
                s.pixel[n++] = v;
                data.lo = min(data.lo, v);
                data.hi = max(data.hi, v);
            }
            if (n != kSize) throw runtime_error("像素数不是 64");
        }
        catch (const exception& e) {
            cerr << "  跳过 " << path << " 第 " << lineNo << " 行: " << e.what() << "\n";
            continue;
        }
        data.samples.push_back(s);
    }
    return true;
}

// ---------- 2. 参考集与测试集分离检查（验收要求） ----------
bool hasOverlap(const vector<Sample>& ref, const vector<Sample>& test) {
    set<array<double, kSize>> seen;
    for (const auto& s : ref) seen.insert(s.pixel);
    int dup = 0;
    for (const auto& s : test) {
        if (seen.count(s.pixel)) ++dup;
    }
    if (dup > 0) {
        cerr << "警告：测试集中有 " << dup
            << " 条样本与参考集完全重复，违反「两者分开」要求！\n";
    }
    return dup > 0;
}

// ---------- 3. 用同一套 min-max 尺度归一化两个集合 ----------
void normalize(vector<Sample>& samples, double lo, double hi) {
    const bool valid = isfinite(lo) && isfinite(hi) && hi > lo;
    for (auto& s : samples) {
        for (double& v : s.pixel) {
            v = valid ? (v - lo) / (hi - lo) : 0.0;
        }
    }
}

// ---------- 4. 字符深浅显示 8x8 矩阵 ----------
void showSample(const Sample& s) {
    static const char ramp[] = " .:-=+*#%@";   // 从浅到深
    cout << "样本 #" << s.id << "  标签: " << s.label << "\n";
    for (int r = 0; r < kSide; ++r) {
        for (int c = 0; c < kSide; ++c) {
            double v = clamp(s.pixel[r * kSide + c], 0.0, 1.0);
            int idx = static_cast<int>(llround(v * (sizeof(ramp) - 2)));
            cout << ramp[idx] << ramp[idx] << ' ';
        }
        cout << '\n';
    }
}

// ---------- 5. 距离度量 ----------
double calcDist(const Sample& a, const Sample& b, Metric m) {
    if (m == Metric::Manhattan) {
        double sum = 0.0;
        for (int i = 0; i < kSize; ++i) sum += fabs(a.pixel[i] - b.pixel[i]);
        return sum;
    }
    if (m == Metric::Cosine) {
        double dot = 0.0, na = 0.0, nb = 0.0;
        for (int i = 0; i < kSize; ++i) {
            dot += a.pixel[i] * b.pixel[i];
            na += a.pixel[i] * a.pixel[i];
            nb += b.pixel[i] * b.pixel[i];
        }
        if (na <= 0.0 || nb <= 0.0) return 1.0;   // 全黑样本
        return 1.0 - dot / (sqrt(na) * sqrt(nb));
    }
    double sum = 0.0;
    for (int i = 0; i < kSize; ++i) {
        double d = a.pixel[i] - b.pixel[i];
        sum += d * d;
    }
    return sqrt(sum);
}

// ---------- 6. KNN 预测：显示近邻、可加权、明确平票规则 ----------
// 平票规则：① 票数/权重得分最高 ② 同类近邻距离和最小 ③ 标签数字最小
Prediction predict(const Sample& target, const vector<Sample>& refs,
    int k, Metric metric, bool weighted) {
    vector<Neighbor> all;
    all.reserve(refs.size());
    for (const auto& s : refs) {
        all.push_back({ s.id, s.label, calcDist(target, s, metric) });
    }
    sort(all.begin(), all.end(), [](const Neighbor& a, const Neighbor& b) {
        if (a.dist != b.dist) return a.dist < b.dist;
        return a.id < b.id;                       // 保证结果可复现
        });

    Prediction res;
    res.neighbors.assign(all.begin(), all.begin() + k);
    for (const auto& n : res.neighbors) {
        double w = weighted ? 1.0 / (n.dist + 1e-9) : 1.0;
        res.score[n.label] += w;
        res.distSum[n.label] += n.dist;
    }

    double best = -1.0;
    for (int c = 0; c < kClasses; ++c) best = max(best, res.score[c]);
    int tieCount = 0;
    for (int c = 0; c < kClasses; ++c) {
        if (fabs(res.score[c] - best) < 1e-9) ++tieCount;
    }
    res.tie = (tieCount > 1);

    int label = -1;
    double minSum = numeric_limits<double>::infinity();
    for (int c = 0; c < kClasses; ++c) {
        if (fabs(res.score[c] - best) >= 1e-9) continue;
        if (label == -1 || res.distSum[c] < minSum - 1e-9) {
            label = c;
            minSum = res.distSum[c];
        }
    }
    res.label = label;
    return res;
}

// ---------- 7. 评估 + 保存逐条识别记录 ----------
Metrics evaluate(const vector<Sample>& test, const vector<Sample>& refs,
    int k, Metric metric, bool weighted, ostream* record = nullptr) {
    Metrics m;
    m.total = static_cast<int>(test.size());
    for (int i = 0; i < m.total; ++i) {
        const Sample& s = test[i];
        Prediction p = predict(s, refs, k, metric, weighted);
        m.actual[s.label]++;
        m.predicted[p.label]++;
        m.confusion[s.label][p.label]++;
        if (p.label == s.label) m.correct++;
        else m.wrongIds.push_back(i);

        if (record) {
            *record << s.id << ',' << s.label << ',' << p.label << ','
                << (p.label == s.label ? "OK" : "WRONG")
                << ',' << (p.tie ? "TIE" : "") << ",K=" << k
                << ",metric=" << metricName(metric)
                << ",weighted=" << (weighted ? 1 : 0) << ',';
            for (size_t j = 0; j < p.neighbors.size(); ++j) {
                const auto& n = p.neighbors[j];
                if (j) *record << ';';
                *record << n.id << ':' << n.label << ':'
                    << fixed << setprecision(4) << n.dist;
            }
            *record << '\n';
        }
    }
    return m;
}

double accuracy(const Metrics& m) {
    return m.total ? 100.0 * m.correct / m.total : 0.0;
}

void printSummary(const Metrics& m, const vector<Sample>& test,
    const vector<Sample>& refs, int k, Metric metric, bool weighted,
    ostream& out) {
    out << "\n========== 统计结果 ==========\n"
        << "K=" << k << "  距离=" << metricName(metric)
        << "  加权投票=" << (weighted ? "开" : "关") << "\n"
        << "测试样本数: " << m.total << "   正确: " << m.correct
        << "   错误: " << m.total - m.correct
        << "   准确率: " << fixed << setprecision(2) << accuracy(m) << "%\n";

    out << "\n各类召回率：\n";
    for (int c = 0; c < kClasses; ++c) {
        double rate = m.actual[c] ? 100.0 * m.confusion[c][c] / m.actual[c] : 0.0;
        out << "  数字 " << c << ": " << setw(5) << m.confusion[c][c] << "/"
            << setw(3) << m.actual[c] << " = " << setw(6) << rate << "%\n";
    }

    out << "\n混淆矩阵（行=真实，列=预测）：\n        ";
    for (int c = 0; c < kClasses; ++c) out << setw(4) << c;
    out << '\n';
    for (int r = 0; r < kClasses; ++r) {
        out << "真实 " << r << ':';
        for (int c = 0; c < kClasses; ++c) out << setw(4) << m.confusion[r][c];
        out << '\n';
    }

    vector<tuple<int, int, int>> pairs;   // (混淆总数, 真实, 预测)
    for (int a = 0; a < kClasses; ++a) {
        for (int b = a + 1; b < kClasses; ++b) {
            pairs.emplace_back(m.confusion[a][b] + m.confusion[b][a], a, b);
        }
    }
    sort(pairs.rbegin(), pairs.rend());
    out << "\n最容易混淆的数字对：\n";
    for (int i = 0; i < min(5, static_cast<int>(pairs.size())); ++i) {
        auto [cnt, a, b] = pairs[i];
        if (cnt == 0) break;
        out << "  " << a << " <-> " << b << " : " << cnt << " 次"
            << " (" << a << "判为" << b << " " << m.confusion[a][b]
            << " 次, " << b << "判为" << a << " " << m.confusion[b][a] << " 次)\n";
    }

    out << "\n典型错误示例（最多 5 条）：\n";
    for (int i = 0; i < min(5, static_cast<int>(m.wrongIds.size())); ++i) {
        const Sample& s = test[m.wrongIds[i]];
        Prediction p = predict(s, refs, k, metric, weighted);
        out << "  样本 #" << s.id << " 真实=" << s.label
            << " 预测=" << p.label << (p.tie ? " (平票)" : "")
            << "  最近邻=" << p.neighbors[0].label
            << " (" << fixed << setprecision(3) << p.neighbors[0].dist << ")\n";
    }
}

// ---------- 8. 交互式读取合法 K ----------
int readK(int maxK) {
    int k = 0;
    while (true) {
        cout << "请输入 K (1 ~ " << maxK << "): ";
        if (cin >> k && k >= 1 && k <= maxK) break;
        cout << "K 必须是 1 到 " << maxK << " 之间的正整数，请重新输入。\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return k;
}

int readChoice(const string& prompt, int lo, int hi) {
    int v = 0;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) break;
        cout << "请输入 " << lo << " ~ " << hi << " 之间的整数。\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return v;
}

// ---------- 9. 可选拓展：加噪实验 ----------
vector<Sample> addNoise(const vector<Sample>& src, double sigma, mt19937& rng) {
    normal_distribution<double> noise(0.0, sigma);
    vector<Sample> out = src;
    for (auto& s : out) {
        for (double& v : s.pixel) {
            v = clamp(v + noise(rng), 0.0, 1.0);
        }
    }
    return out;
}

int main(int argc, char* argv[]) {
    string refPath = (argc > 1) ? argv[1] : "reference.csv";
    string testPath = (argc > 2) ? argv[2] : "test.csv";

    LoadedData refData, testData;
    if (!loadCSV(refPath, refData) || !loadCSV(testPath, testData)) return 1;
    if (refData.samples.empty() || testData.samples.empty()) {
        cerr << "参考集或测试集为空，无法识别。\n";
        return 1;
    }

    cout << "参考样本: " << refData.samples.size()
        << "   测试样本: " << testData.samples.size() << "\n";
    // 归一化之前先检查两集合是否存在相同样本
    hasOverlap(refData.samples, testData.samples);

    const double lo = min(refData.lo, testData.lo);
    const double hi = max(refData.hi, testData.hi);
    cout << "统一像素范围: [" << lo << ", " << hi << "] -> [0, 1]\n";
    normalize(refData.samples, lo, hi);
    normalize(testData.samples, lo, hi);

    cout << "\n--- 查看前 2 条参考样本（字符深浅表示）---\n";
    for (int i = 0; i < min(2, static_cast<int>(refData.samples.size())); ++i)
        showSample(refData.samples[i]);
    cout << "\n--- 查看前 2 条测试样本 ---\n";
    for (int i = 0; i < min(2, static_cast<int>(testData.samples.size())); ++i)
        showSample(testData.samples[i]);

    int k = readK(static_cast<int>(refData.samples.size()));
    int metricId = readChoice("选择距离度量 (0=欧氏 1=曼哈顿 2=余弦): ", 0, 2);
    int weighted = readChoice("是否距离加权投票 (0=否 1=是): ", 0, 1);
    Metric metric = static_cast<Metric>(metricId);
    bool useWeight = (weighted == 1);

    // 单次识别并保存逐条记录
    ofstream rec("recognition_records.csv", ios::binary);
    rec << "\xEF\xBB\xBF";   // UTF-8 BOM，方便 Excel 打开中文列
    rec << "sample_id,actual,predicted,result,tie,config,neighbors(id:label:dist)\n";
    Metrics m = evaluate(testData.samples, refData.samples, k, metric, useWeight, &rec);
    rec.close();

    ofstream stat("statistics.txt");
    printSummary(m, testData.samples, refData.samples, k, metric, useWeight, cout);
    printSummary(m, testData.samples, refData.samples, k, metric, useWeight, stat);

    // 拓展 1：不同 K 值对比
    stat << "\n========== 拓展：不同 K 值对比 (" << metricName(metric)
        << ", " << (useWeight ? "加权" : "不加权") << ") ==========\n";
    cout << "\n--- 不同 K 值对比 ---\n";
    for (int kk : {1, 3, 5, 7, 9, 11, 15, 21}) {
        if (kk > static_cast<int>(refData.samples.size())) break;
        Metrics mk = evaluate(testData.samples, refData.samples, kk, metric, useWeight);
        cout << "  K=" << setw(2) << kk << "  准确率=" << fixed
            << setprecision(2) << accuracy(mk) << "%\n";
        stat << "  K=" << setw(2) << kk << "  准确率=" << fixed
            << setprecision(2) << accuracy(mk) << "%\n";
    }

    // 拓展 2：不同距离与加权方式对比
    stat << "\n========== 拓展：距离度量 x 加权方式对比 (K=" << k << ") ==========\n";
    cout << "\n--- 距离度量 x 加权方式对比 (K=" << k << ") ---\n";
    for (int mi = 0; mi < 3; ++mi) {
        for (int w = 0; w < 2; ++w) {
            Metrics mm = evaluate(testData.samples, refData.samples, k,
                static_cast<Metric>(mi), w == 1);
            cout << "  " << metricName(static_cast<Metric>(mi))
                << "  加权=" << (w ? "是" : "否")
                << "  准确率=" << fixed << setprecision(2) << accuracy(mm) << "%\n";
            stat << "  " << metricName(static_cast<Metric>(mi))
                << "  加权=" << (w ? "是" : "否")
                << "  准确率=" << fixed << setprecision(2) << accuracy(mm) << "%\n";
        }
    }

    // 拓展 3：加噪鲁棒性实验（对归一化后的测试样本加噪）
    stat << "\n========== 拓展：测试样本加噪实验 (K=" << k << ") ==========\n";
    cout << "\n--- 加噪实验 ---\n";
    mt19937 rng(42);   // 固定种子，结果可复现
    for (double sigma : {0.02, 0.05, 0.10}) {
        vector<Sample> noisy = addNoise(testData.samples, sigma, rng);
        Metrics mn = evaluate(noisy, refData.samples, k, metric, useWeight);
        cout << "  噪声 sigma=" << sigma << "  准确率=" << fixed
            << setprecision(2) << accuracy(mn) << "%\n";
        stat << "  噪声 sigma=" << sigma << "  准确率=" << fixed
            << setprecision(2) << accuracy(mn) << "%\n";
    }

    cout << "\n已保存: recognition_records.csv（逐条识别记录与近邻明细）\n"
        << "        statistics.txt（准确率、混淆矩阵、易混淆数字、典型错误与拓展对比）\n";
    return 0;
}
