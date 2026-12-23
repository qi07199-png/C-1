#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

class Question {
public:
    int id;
    string type, title, keys, answer;

    set<string> getKeys() const {
        istringstream in(keys);
        string word;
        set<string> result;
        while (in >> word) result.insert(word);
        return result;
    }
};

struct Match {
    int index;
    double value;
};

vector<Question> bank;
map<string, string> words;
const double LIMIT = 0.60;

void makeWords() {
    words.clear();
    for (const Question& q : bank)
        for (string w : q.getKeys()) words[w] = w;

    ifstream file("words.txt");
    if (!file) cout << "缺少 words.txt，暂时只匹配标准词。\n";
    string other, standard;
    while (file >> other >> standard)
        if (words.count(standard) && !words.count(other)) words[other] = standard;
}

set<string> findWords(string text) {
    set<string> result;
    for (const auto& p : words) {
        if (text.find(p.first) != string::npos)
            result.insert(p.second);
    }
    return result;
}

double score(const set<string>& a, const set<string>& b) {
    int same = 0;
    for (string w : a) {
        if (b.count(w)) same++;
    }
    int total = (int)a.size() + (int)b.size() - same;
    if (total == 0) return 0;
    return 1.0 * same / total;
}

bool better(Match a, Match b) {
    if (a.value != b.value) return a.value > b.value;
    return bank[a.index].id < bank[b.index].id;
}

vector<Match> searchQA(const set<string>& input) {
    vector<Match> result;
    if (input.empty()) return result;
    for (int i = 0; i < (int)bank.size(); i++) {
        double s = score(input, bank[i].getKeys());
        if (s >= LIMIT) result.push_back({i, s});
    }
    sort(result.begin(), result.end(), better);
    if (result.size() > 3) result.resize(3);
    return result;
}

string readText(string tip) {
    string s;
    while (cin) {
        cout << tip;
        if (!getline(cin, s)) return "";
        if (s.find_first_not_of(" \t\r") != string::npos && s.find('|') == string::npos) {
            int start = (int)s.find_first_not_of(" \t\r");
            int end = (int)s.find_last_not_of(" \t\r");
            return s.substr(start, end - start + 1);
        }
        cout << "内容不能为空，也不能含有竖线。\n";
    }
    return "";
}

int number(string s) {
    istringstream in(s);
    int n;
    char extra;
    if (!(in >> n) || (in >> extra)) return -1;
    return n;
}

bool load() {
    ifstream file("qa.txt");
    if (!file) cout << "没有找到 qa.txt，可以先添加问答。\n";
    string line, id;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream row(line);
        Question q;
        getline(row, id, '|');
        q.id = number(id);
        getline(row, q.type, '|');
        getline(row, q.title, '|');
        getline(row, q.keys, '|');
        getline(row, q.answer);
        if (q.id <= 0 || q.id > 999999 || q.type.empty() || q.title.empty()
            || q.getKeys().empty() || q.answer.empty())
            return false;
        for (const Question& old : bank)
            if (old.id == q.id || old.title == q.title) return false;
        bank.push_back(q);
    }
    makeWords();
    return true;
}

bool save(const vector<Question>& data) {
    ofstream file("qa.txt");
    for (const Question& q : data)
        file << q.id << '|' << q.type << '|' << q.title << '|' << q.keys << '|' << q.answer << '\n';
    file.close();
    return file.good();
}

void ask() {
    string text = readText("请输入问题 > ");
    if (!cin) return;
    set<string> input = findWords(text);
    cout << "找到的关键词  ";
    for (string w : input) cout << w << " ";
    if (input.empty()) cout << "无";
    cout << '\n';

    vector<Match> result = searchQA(input);
    int count = (int)result.size();
    int choice = 0;
    if (count == 0) {
        cout << "未找到答案，请换个说法或补充关键词。\n";
    } else {
        for (int i = 0; i < count; i++) {
            const Question& q = bank[result[i].index];
            cout << i + 1 << ". " << q.title << "  相似度 " << result[i].value << '\n';
            cout << "   " << q.answer << '\n';
        }
        do {
            choice = number(readText("哪条答案解决了问题？输入序号，都没解决输入 0 > "));
            if (!cin) return;
        } while (choice < 0 || choice > count);
    }

    ofstream log("history.txt", ios::app);
    if (count == 0) log << "未解决  " << text << "  未找到答案\n";
    else if (choice == 0) log << "未解决  " << text << "  首条答案  " << bank[result[0].index].answer << '\n';
    else log << "已解决  " << text << "  采用的答案  " << bank[result[choice - 1].index].answer << '\n';
    log.close();
    if (!log) cout << "记录保存失败，请检查文件权限。\n";
    else cout << "已保存本次提问。\n";
}

void showHistory(bool onlyUnsolved) {
    ifstream file("history.txt");
    string line;
    int total = 0, unsolved = 0;
    while (getline(file, line)) {
        total++;
        bool failed = line.find("未解决") == 0;
        if (failed) unsolved++;
        if (!onlyUnsolved || failed) cout << line << '\n';
    }
    cout << "共提问 " << total << " 次，其中未解决 " << unsolved << " 次。\n";
}

void showBank() {
    cout << "题库共有 " << bank.size() << " 条问答。\n";
    for (const Question& q : bank)
        cout << q.id << " [" << q.type << "] " << q.title << " (" << q.keys << ")\n   " << q.answer << '\n';
}

void edit(int action) {
    vector<Question> data = bank;
    int pos = (int)data.size();
    Question q;
    if (action == 3) {
        q.id = 1;
        for (const Question& old : data)
            if (old.id >= q.id) q.id = old.id + 1;
        if (q.id > 999999) {
            cout << "编号已用完。\n";
            return;
        }
    } else {
        int id = number(readText("输入要操作的问答编号 > "));
        for (int i = 0; i < (int)data.size(); i++)
            if (data[i].id == id) pos = i;
        if (pos == (int)data.size()) {
            cout << "没有这个编号。\n";
            return;
        }
        q = data[pos];
        cout << "原问题  " << q.title << '\n';
    }
    if (action == 5) {
        if (readText("确定删除？输入 y 确认 > ") != "y") return;
        data.erase(data.begin() + pos);
    } else {
        q.title = readText("标准问题 > ");
        for (const Question& old : data) {
            if (old.title == q.title && old.id != q.id) {
                cout << "问题重复，已取消。\n";
                return;
            }
        }
        q.type = readText("分类 > ");
        q.keys = readText("关键词（用空格隔开）> ");
        q.answer = readText("答案 > ");
        if (!cin) return;
        if (action == 3) data.push_back(q);
        else data[pos] = q;
    }
    if (save(data)) {
        bank = data;
        makeWords();
        cout << "题库已保存。\n";
    } else cout << "保存失败，请检查文件权限。\n";
}

void test() {
    ifstream file("tests.txt");
    int expected, inside = 0, outside = 0, correct = 0, rejected = 0;
    string text;
    while (file >> expected && getline(file, text)) {
        vector<Match> result = searchQA(findWords(text));
        int actual = 0;
        if (!result.empty()) actual = bank[result[0].index].id;
        if (expected == 0) {
            outside++;
            if (actual == 0) rejected++;
        } else {
            inside++;
            if (actual == expected) correct++;
        }
        cout << text << "  预期 " << expected << "  实际 " << actual;
        if (actual == expected) cout << "  正确\n";
        else cout << "  错误\n";
    }
    if (inside + outside == 0) cout << "没有读到测试题，请检查 tests.txt。\n";
    if (inside > 0) cout << "库内首答正确 " << correct << "/" << inside << '\n';
    if (outside > 0) cout << "库外正确拒答 " << rejected << "/" << outside << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    if (!load()) {
        cout << "qa.txt 中有重复或格式错误的记录，请检查后重试。\n";
        return 1;
    }
    cout << "校园问答系统（教学示例）  已加载 " << bank.size() << " 条问答。\n";
    while (cin) {
        cout << "\n1 提问    2 查看题库    3 新增    4 修改    5 删除\n"
             << "6 看记录  7 未解决问题  8 自动测试          0 退出\n";
        int n = number(readText("请选择 > "));
        if (!cin || n == 0) break;
        if (n == 1) ask();
        else if (n == 2) showBank();
        else if (n >= 3 && n <= 5) edit(n);
        else if (n == 6) showHistory(false);
        else if (n == 7) showHistory(true);
        else if (n == 8) test();
        else cout << "请输入 0 到 8 的数字。\n";
    }
    return 0;
}
