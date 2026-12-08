#ifndef OBJIMPORTER_H
#define OBJIMPORTER_H
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>
#include "mesh.h"

class OBJImporter
{
public:
    OBJImporter();
    static void exportObj(const std::string& filename, Mesh* mesh);
    static void exportObjFromRef(const std::string& filename, Mesh& mesh);

    static Mesh loadFromFile(const std::string& filename);

};

#endif // OBJIMPORTER_H
