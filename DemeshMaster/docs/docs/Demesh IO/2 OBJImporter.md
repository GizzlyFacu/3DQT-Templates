# OBJImporter
### Details
*also exports .objs*

- .OBJ Files using tinyobjloader
### Registered as:
```C++
//AssetIO 
AssetIOService assetIO(modelManager);
qmlRegisterSingletonInstance<AssetIOService>("com.demesh.io", 1, 0, "AssetIO", &assetIO);
```
??? note "Code .h"
    ```C++ title="OBJImporter.h"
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
        static Mesh loadFromFile(const std::string& filename);
    
    };
    
    #endif // OBJIMPORTER_H
    
    ```
??? note "Code .cpp"
    ```C++ title="OBJImporter.cpp"
    #include "objimporter.h"
    #define TINYOBJLOADER_IMPLEMENTATION
    #include "../include/tiny_obj_loader.h"
    
    void OBJImporter::exportObj(const std::string& filename, Mesh* mesh)
    {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "[OBJimporter::export]Error: No se pudo abrir el archivo para escribir." << std::endl;
            return;
        }
    
        // 1. Escribir vértices
        // Iteramos de 3 en 3 porque cada vértice es (x, y, z)
        for (size_t i = 0; i < mesh->Vertex.size(); i += 3) {
            file << "v " << mesh->Vertex[i]     << " "
                 << mesh->Vertex[i + 1] << " "
                 << mesh->Vertex[i + 2] << "\n";
        }
    
        // 2. Escribir caras (triángulos)
        // Asumimos que la malla está compuesta por triángulos (3 índices por cara)
        for (size_t i = 0; i < mesh->Index.size(); i += 3) {
            // IMPORTANTE: Sumamos 1 porque el formato OBJ empieza a contar desde 1
            file << "f " << mesh->Index[i]     + 1 << " "
                 << mesh->Index[i + 1] + 1 << " "
                 << mesh->Index[i + 2] + 1 << "\n";
        }
    
        file.close();
    }
    
    Mesh OBJImporter::loadFromFile(const std::string &filename)
    {
        std::string inputfile = filename;
        tinyobj::ObjReaderConfig reader_config;
        //reader_config.mtl_search_path = "./"; // later if I want materials I can add this
    
        tinyobj::ObjReader reader;
    
        if (!reader.ParseFromFile(inputfile, reader_config)) {
            if (!reader.Error().empty()) {
                std::cerr << "TinyObjReader: " << reader.Error();
            }
            exit(1);
        }
    
        if (!reader.Warning().empty()) {
            std::cout << "TinyObjReader: " << reader.Warning();
        }
    
        auto& attrib = reader.GetAttrib();
        auto& shapes = reader.GetShapes();
    
        // 1. Extraer Vértices
        // tinyobj guarda los vértices como [x1, y1, z1, x2, y2, z2...]
        Mesh modelMesh;
        for (size_t i = 0; i < attrib.vertices.size(); i += 3) {
            /*
            std::cout<<"Vertexs: "<<attrib.vertices.at(i)<<" "
                                  <<attrib.vertices.at(i+1)<<" "
                                  <<attrib.vertices.at(i+2)<<"\n";
            */
        }
        modelMesh.Vertex = attrib.vertices;
        // 2. Extraer Índices (Triángulos)
        for (const auto& shape : shapes) {
            // Asumiendo que la malla está triangulada
            for (size_t f = 0; f < shape.mesh.indices.size(); f += 3) {
                /*
                std::cout<<"Indices: "<<shape.mesh.indices.at(f).vertex_index<<" "
                          <<shape.mesh.indices.at(f+1).vertex_index<<" "
                          <<shape.mesh.indices.at(f+2).vertex_index<<"\n";
                */
                modelMesh.Index.push_back(shape.mesh.indices.at(f).vertex_index);
                modelMesh.Index.push_back(shape.mesh.indices.at(f+1).vertex_index);
                modelMesh.Index.push_back(shape.mesh.indices.at(f+2).vertex_index);
            }
        }
        return modelMesh;
    }
    ```