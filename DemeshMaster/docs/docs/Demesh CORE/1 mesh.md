# Mesh
```C++ title="Mesh.h"
#ifndef UTILS_H
#define UTILS_H
#include <vector>
#include <cstdint>
struct Mesh{
    std::vector<float> Vertex;
    std::vector<uint32_t> Index;
};
#endif // UTILS_H
```
### Details:
*Mesh representation on the CPU side, is the base for every 3D model in this project*

### Usage:

this struct is actually used for:

- Load / import meshes from extern classes, for example AssetIOService