#include <fstream>
#include <sstream>
#include <vector>
#include <string>

#include <../include/read_result.hpp>

read_result read_XML() {
    read_result res;
    std::vector<std::string> lines;
    std::ifstream input("./data/src/ARCHIVE.XML");
    std::stringstream buffer;
    buffer << input.rdbuf();
    input.close();

    for(std::string line; std::getline(buffer,line);) {
        lines.push_back(line);
    }

    std::vector<std::string> segments;
    std::string line = lines.at(500);
    std::stringstream stream(line);

    for(std::string segment; std::getline(stream,segment,'"');) {
        segments.push_back(segment);
    }

    res.original_offset = std::stoi(segments.at(3));
    res.original_size = std::stoi(segments.at(5));
    return res;
}
