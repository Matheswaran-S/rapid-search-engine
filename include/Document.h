#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>

class Document {
public:
    int id;
    std::string filename;
    std::string content;

    Document();

    Document(int id,
             const std::string& filename,
             const std::string& content);
};

#endif