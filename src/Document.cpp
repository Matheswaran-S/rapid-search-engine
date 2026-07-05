#include "../include/Document.h"

Document::Document() {}

Document::Document(int id,
                   const std::string& filename,
                   const std::string& content)
{
    this->id = id;
    this->filename = filename;
    this->content = content;
}