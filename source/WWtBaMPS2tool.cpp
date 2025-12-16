#include <../include/read_XML.hpp>
#include <../include/edit_IMP.hpp>
#include <../include/edit_XML.hpp>

int main() {
    //read the metadata for the questions text chunk from the metadata XML file
    read_result read = read_XML();
    //write a copy of the binary IMP file with custom questions replacing the originals
    edit_result edit = edit_IMP(read.original_offset, read.original_size);
    //create a copy of the metadata XML file with the new offset and size for each chunk starting from the questions text chunk
    edit_XML(edit.original_IMP_size, edit.edited_IMP_size, read.original_size);
}