#include <fstream>
#include <sstream>
#include <vector>
#include <string>

#include <../include/edit_result.hpp>
#include <../include/load_questions.hpp>

#define MAGICOFFSET 7
#define MAGICSIZE -12

edit_result edit_IMP(int original_offset, int original_size) {
    std::vector<std::vector<question>> loaded_questions;
    load_questions(loaded_questions);

    //apply magic numbers to get the questions plain text chunk from the binary IMP file
    int offset = original_offset + MAGICOFFSET;
    int size = original_size + MAGICSIZE;

    std::wifstream input("./data/src/ARCHIVE.IMP", std::ios::binary);
    std::wofstream output("./data/dst/ARCHIVE.IMP", std::ios::binary | std::ios::out);

    input.seekg (0, input.end);
    int original_IMP_size = input.tellg();
    int end_chunk_size = original_IMP_size - offset - size;

    input.seekg(0,input.beg);

    wchar_t *start_chunk = new wchar_t[offset];
    input.read(&start_chunk[0],offset);
    output.write(&start_chunk[0],offset);
    delete start_chunk;
    
    std::wstring question_chunk;
    question_chunk.resize(size);
    input.read(&question_chunk[0],size);

    std::wstring new_question_chunk;
    std::vector<std::wstring> questions_segments;
    std::wstringstream stream(question_chunk);
    for(std::wstring segment; std::getline(stream,segment);) {
        questions_segments.push_back(segment);
    }
    
    std::vector<int> level_indices;
    level_indices.resize(21);
    for(int i = 0; i < 21; i++) {
        level_indices.at(i) = 0;
    }

    for(int i = 0; true;) {
        if(i+10 > questions_segments.size() - 1) {
            break;
        }

        std::wstring ref = questions_segments.at(i);
        std::wstring level = questions_segments.at(i+8);
        int lvl = std::stoi(level.substr(level.size()-3,level.size()-1));

        std::vector<question> current_level = loaded_questions.at(lvl);
        if(level_indices.at(lvl) > current_level.size() - 1) level_indices.at(lvl) = 0;
        question q = current_level.at(level_indices.at(lvl));
        level_indices.at(lvl) = level_indices.at(lvl) + 1;

        std::wstring cat = questions_segments.at(i+9);
        std::wstring sub = questions_segments.at(i+10);
        std::wstring r = L"\r";
        
        new_question_chunk
            .append(ref).append(L"\n")
            .append(q.q).append(L"\n")
            .append(q.a).append(L"\n")
            .append(q.b).append(L"\n")
            .append(q.c).append(L"\n")
            .append(q.d).append(L"\n")
            .append(q.ans).append(L"\n")
            .append(q.fidy).append(L"\n")
            .append(level).append(L"\n")
            .append(cat).append(L"\n")
            .append(sub).append(L"\n")
            .append(r).append(L"\n");
        i += 12;
    }

    new_question_chunk.pop_back(); //pop extra CR
    new_question_chunk.pop_back(); //pop extra LF
    output.write(&new_question_chunk[0],new_question_chunk.size());

    wchar_t *end_chunk = new wchar_t[end_chunk_size];
    input.read(&end_chunk[0],end_chunk_size);
    output.write(&end_chunk[0],end_chunk_size);
    delete end_chunk;

    edit_result res;
    res.original_IMP_size = original_IMP_size;
    res.edited_IMP_size = output.tellp();

    input.close();
    output.close();

    return res;
}