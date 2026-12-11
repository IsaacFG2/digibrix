module;
#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"
export module mesh_manager;
import std;
import basic_types;
using namespace std;
using namespace tinyobj;
const ObjReaderConfig meshConfig;
export struct MeshVertex {
	Vector3 position;
	Vector3 normal;
	Vector2 textureCoordinates;
	MeshVertex(Vector3 POS, Vector3 NORM, Vector2 UV) : position(POS), normal(NORM.Unit()), textureCoordinates(UV) {}
};
// Later going to become BasePart.
export struct Mesh {
	vector<vector<MeshVertex>> convexShapes;
	Vector3 meshPosition;
};
export struct Camera {
	Vector3 cameraPosition;
};
