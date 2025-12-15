#include <charconv>
#include <cmdline.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * sentr
 *
 * Usage:
 *   sentr <sentence> [width=50] [fillchar='=']
 *   sentr -h | --help
 *
 * Options:
 *   -h --help     Show this screen.
 */

int terminal_width(string str);

int main(int argc, char **argv) {
    // 配置解析器
    cmdline::parser p;
    p.add("help", 'h', "Show this screen.");
    p.add("padding", 'p', "Whether to add spaces to the left and right of the sentence.");
    p.add<string>("sentence", 's', "The sentence to be formatted.", false, "");
    p.add<int>("width", 'w', "Total width of the output", false, 50);
    p.add<string>("fillchar", 'f', "The character to fill the output with.", false, "=");
    p.parse_check(argc, argv);

    // 解析输入参数
    vector<string> args = p.rest();
    string sentence;
    int width;
    char fillchar;
    if (args.size() == 0) {
        sentence = p.get<string>("sentence");
        if (sentence.empty()) {
            cout << p.usage();
            return 0;
        }
        width = p.get<int>("width");
        fillchar = p.get<string>("fillchar")[0];
    } else if (args.size() == 1) {
        sentence = args[0];
        width = p.get<int>("width");
        fillchar = p.get<string>("fillchar")[0];
    } else if (args.size() == 2) {
        sentence = args[0];
        auto [ptr, ec] = from_chars(args[1].data(), args[1].data() + args[1].size(), width);
        if (ec != std::errc()) {
            cout << "Invalid width argument.\n";
            cout << p.usage();
            return 0;
        }
        fillchar = p.get<string>("fillchar")[0];
    } else if (args.size() == 3) {
        sentence = args[0];
        auto [ptr, ec] = from_chars(args[1].data(), args[1].data() + args[1].size(), width);
        if (ec != std::errc()) {
            cout << "Invalid width argument.\n";
            cout << p.usage();
            return 0;
        }
        fillchar = args[2][0];
    } else {
        cout << "Invalid arguments.\n";
        cout << p.usage();
        return 0;
    }

    // 格式化输出
    int padding = p.exist("padding");
    int left_width = ( width - terminal_width(sentence) - padding * 2 ) / 2;
    int right_width = width - terminal_width(sentence) - padding * 2 - left_width;
    for (int i = 0; i < left_width; i++) {
        cout << fillchar;
    }
    if (padding) {
        cout << " ";
    }
    cout << sentence;
    if (padding) {
        cout << " ";
    }
    for (int i = 0; i < right_width; i++) {
        cout << fillchar;
    }
    cout << "\n";
    return 0;
}

int terminal_width(string str) {
    int count = 0;
    for (auto c = str.begin(); c != str.end();) {
        if (*c >= 0 && *c <= 127) {
            count++;
            c++;
        } else {
            count += 2;
            c += 3;
        }
    }
    return count;
}
