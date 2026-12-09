export module basic_types;
import std;
using namespace std;
export struct Vector3 {
	float X, Y, Z;
	static const Vector3 zero;
	static const Vector3 one;
	static const Vector3 xAxis;
	static const Vector3 yAxis;
	static const Vector3 zAxis;
	Vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
	static const Vector3 fromScalar(float value) {
		return Vector3{value, value, value};
	}
	float Magnitude() const {
		return sqrt(X * X + Y * Y + Z * Z);
	}
	Vector3 Unit() const {
		return *this / Magnitude();
	}
	Vector3 operator+(const Vector3& other) const {
		return {X + other.X, Y + other.Y, Z + other.Z};
	}
	Vector3 operator-(const Vector3& other) const {
		return {X - other.X, Y - other.Y, Z - other.Z};
	}
	Vector3 operator*(const Vector3& other) const {
		return {X * other.X, Y * other.Y, Z * other.Z};
	}
	Vector3 operator/(const Vector3& other) const {
		return {X / other.X, Y / other.Y, Z / other.Z};
	}
	Vector3 operator*(float scalar) const {
		return {X * scalar, Y * scalar, Z * scalar};
	}
	Vector3 operator/(float scalar) const {
		return {X / scalar, Y / scalar, Z / scalar};
	}
};
inline Vector3 operator*(float scalar, const Vector3& vector) {
	return vector * scalar;
}
const Vector3 Vector3::zero = {0.0f, 0.0f, 0.0f};
const Vector3 Vector3::one = {1.0f, 1.0f, 1.0f};
const Vector3 Vector3::xAxis = {1.0f, 0.0f, 0.0f};
const Vector3 Vector3::yAxis = {0.0f, 1.0f, 0.0f};
const Vector3 Vector3::zAxis = {0.0f, 0.0f, 1.0f};
export struct Vector2 {
	float X, Y;
	static const Vector2 zero;
	static const Vector2 one;
	static const Vector2 xAxis;
	static const Vector2 yAxis;
	Vector2(float x, float y) : X(x), Y(y) {}
	static const Vector2 fromScalar(float value) {
		return Vector2{value, value};
	}
	float Magnitude() const {
		return sqrt(X * X + Y * Y);
	}
	Vector2 Unit() const {
		return *this / Magnitude();
	}
	Vector2 operator+(const Vector2& other) const {
		return {X + other.X, Y + other.Y};
	}
	Vector2 operator-(const Vector2& other) const {
		return {X - other.X, Y - other.Y};
	}
	Vector2 operator*(const Vector2& other) const {
		return {X * other.X, Y * other.Y};
	}
	Vector2 operator/(const Vector2& other) const {
		return {X / other.X, Y / other.Y};
	}
	Vector2 operator*(float scalar) const {
		return {X * scalar, Y * scalar};
	}
	Vector2 operator/(float scalar) const {
		return {X / scalar, Y / scalar};
	}
};
inline Vector2 operator*(float scalar, const Vector2& vector) {
	return vector * scalar;
}
const Vector2 Vector2::zero = {0.0f, 0.0f};
const Vector2 Vector2::one = {1.0f, 1.0f};
const Vector2 Vector2::xAxis = {1.0f, 0.0f};
const Vector2 Vector2::yAxis = {0.0f, 1.0f};
export struct MeshVertex {
	Vector3 position;
	Vector3 normal;
	// Vector2 textureCoordinates;
	// MeshVertex(Vector3 POS, Vector3 NORM, Vector2 UV) : position(POS), normal(NORM), textureCoordinates(UV) {}
};
