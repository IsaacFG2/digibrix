export module types;
import std;
using namespace std;
export struct Vector3 {
	float X, Y, Z;
	static const Vector3 zero;
	static const Vector3 one;
	static const Vector3 xAxis;
	static const Vector3 yAxis;
	static const Vector3 zAxis;
	static Vector3 create(float x, float y, float z) {
		return {x, y, z};
	}
	static Vector3 fromScalar(float value) {
		return {value, value, value};
	}
};
const Vector3 Vector3::zero = {0.0f, 0.0f, 0.0f};
const Vector3 Vector3::one = {1.0f, 1.0f, 1.0f};
const Vector3 Vector3::xAxis = {1.0f, 0.0f, 0.0f};
const Vector3 Vector3::yAxis = {0.0f, 1.0f, 0.0f};
const Vector3 Vector3::zAxis = {0.0f, 0.0f, 1.0f};
