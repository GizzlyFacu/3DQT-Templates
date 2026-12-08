#ifndef MESHMODIFIER_H
#define MESHMODIFIER_H

#include "modelmanager.h"
class MeshModifier
{
public:
    MeshModifier()=default;
    void scale(ModelQT* model,float x =1.0f, float y=1.0f, float z=1.0f);
    void scaleFromMesh(Mesh& mesh,float x =1.0f, float y=1.0f, float z=1.0f);
    static void translateFromMesh(Mesh& mesh, float x, float y, float z);
    static Mesh translateToMesh(const Mesh& mesh, float x, float y, float z);

    void setModelManager(ModelManager* repo){
        m_modelManagerInterface = repo;
    }
private:
    ModelManager* m_modelManagerInterface=nullptr;
};

#endif // MESHMODIFIER_H
