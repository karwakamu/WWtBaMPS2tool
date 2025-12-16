#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <locale>
#include <codecvt>

#include <../include/question.hpp>

void load_questions_for_level(std::vector<std::vector<question>> &loaded_questions, int level) {
    std::string path = "./data/questions/";
    path.append(std::to_string(level)).append(".txt");
    std::wifstream input(path);
    const std::locale utf8_locale = std::locale(std::locale(), new std::codecvt_utf8<wchar_t>());
    input.imbue(utf8_locale);
    std::wstringstream buffer;
    buffer << input.rdbuf();
    input.close();

    std::vector<std::wstring> lines;
    for(std::wstring line; std::getline(buffer,line);) {
        lines.push_back(line);
    }

    std::vector<question> current_level;
    for(int i = 0; true;) {
        if(i+6 > lines.size() - 1) {
            break;
        }

        question q;
        q.q = std::wstring(L"Q:").append(lines.at(i)).append(L"\r");
        q.a = std::wstring(L"A:").append(lines.at(i+1)).append(L"\r");
        q.b = std::wstring(L"B:").append(lines.at(i+2)).append(L"\r");
        q.c = std::wstring(L"C:").append(lines.at(i+3)).append(L"\r");
        q.d = std::wstring(L"D:").append(lines.at(i+4)).append(L"\r");
        q.ans = std::wstring(L"ANS:").append(lines.at(i+5)).append(L"\r");
        q.fidy = std::wstring(L"50/50:").append(lines.at(i+6)).append(L"\r");
        current_level.push_back(q);
        i += 8;
    }

    loaded_questions.at(level) = current_level;
}

void load_questions(std::vector<std::vector<question>> &loaded_questions) {
    loaded_questions.resize(21);
    for(int i = 1; i < 16; i++) {
        load_questions_for_level(loaded_questions, i);
    }
    load_questions_for_level(loaded_questions, 20);
}