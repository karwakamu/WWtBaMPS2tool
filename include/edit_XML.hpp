#include <fstream>
#include <sstream>
#include <vector>
#include <string>

void edit_XML(int original_IMP_size, int edited_IMP_size, int original_size) {
    int size_diff = abs(original_IMP_size - edited_IMP_size);

    std::ifstream input("./data/src/ARCHIVE.XML");
    std::stringstream buffer;
    buffer << input.rdbuf();
    input.close();

    std::vector<std::string> lines;
    for(std::string line; std::getline(buffer,line);) {
        lines.push_back(line);
    }

    int prev_value = 0;
    std::vector<int> magic_numbers;
    for(int i = 500; i < 757; i++) {
        std::vector<std::string> segments;
        std::string line = lines.at(i);
        std::stringstream stream(line);

        for(std::string segment; std::getline(stream,segment,'"');) {
            segments.push_back(segment);
        }

        if(segments.size() > 5) {
            int value = std::stoi(segments.at(3));
            int diff = value - prev_value;
            magic_numbers.push_back(diff);
            prev_value = value + std::stoi(segments.at(5));
        }
    }
    
    std::string new_xml;
    for(int i = 0; i < 500; i++) {
        new_xml.append(lines.at(i)).append("\r\n");
    }

    int next_value = 0;
    int j = 1;
    for(int i = 500; i < 757; i++) {
        std::vector<std::string> segments;
        std::string line = lines.at(i);
        std::stringstream stream(line);

        for(std::string segment; std::getline(stream,segment,'"');) {
            segments.push_back(segment);
        }

        if(segments.size() > 5) {
            if(i == 500) {
                segments.at(5) = std::to_string(original_size - size_diff);
            }
            else {
                segments.at(3) = std::to_string(next_value);
            }

            if(i < 752) next_value = std::stoi(segments.at(3)) + std::stoi(segments.at(5)) + magic_numbers.at(j++);
        }

        for(int k = 0; k < segments.size(); k++) {
            new_xml.append(segments.at(k));
            if(k < segments.size() - 1) new_xml.append("\"");
        }

        new_xml.append("\r\n");
    }

    std::ofstream output;
    output.open("./data/dst/ARCHIVE.XML", std::ios::binary | std::ios::out);
    output.write(&new_xml[0],new_xml.size());
    output.close();
}