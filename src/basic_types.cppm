export module basic_types;
import std;
using namespace std;
float sign(float x) {
	uint32_t bits = bit_cast<uint32_t>(x);
	uint32_t notZero = bits & 0x7FFFFFFFu;
	uint32_t isNegative = bits & 0x80000000u;
	uint32_t mask = -(notZero && true);
	uint32_t result = (isNegative | 0x3F800000u) & mask;
	return bit_cast<float>(result);
}
export template<typename Derived>
struct BaseVector {
	Derived Unit() const {
		return self() / self().Magnitude();
	}
	Derived Lerp(const Derived& other, float alpha) const {
		return self() + (other - self()) * alpha;
	}
	Derived Lerp(const Derived& other, const Derived& alpha) const {
		return self() + (other - self()) * alpha;
	}
	float Dot(const Derived& other) const {
		return (self() * other).Sum();
	}
	bool FuzzyEq(const Derived& other, float epsilon = 1e-5f) const {
		float maxAllowedDistance = (self().Magnitude() + 1.0f) * epsilon;
		return (self() - other) <= maxAllowedDistance;
	}
	bool FuzzyNotEq(const Derived& other, float epsilon = 1e-5f) const {
		return !FuzzyEq(other, epsilon);
	}
	Derived MaxMagnitude(const vector<Derived&> others) const {
		Derived result = self();
		for (const Derived& v : others) {
			result = result.MaxMagnitude(v);
		}
		return result;
	}
	Derived MinMagnitude(const vector<Derived&> others) const {
		Derived result = self();
		for (const Derived& v : others) {
			result = result.MinMagnitude(v);
		}
		return result;
	}
	Derived Max(const vector<Derived&> others) const {
		Derived result = self();
		for (const Derived& v : others) {
			result = result.Max(v);
		}
		return result;
	}
	Derived Min(const vector<Derived&> others) const {
		Derived result = self();
		for (const Derived& v : others) {
			result = result.Min(v);
		}
		return result;
	}
	Derived MaxMagnitude(const Derived& other) const {
		return self() > other ? self() : other;
	}
	Derived MinMagnitude(const Derived& other) const {
		return self() < other ? self() : other;
	}
	Derived operator+(float scalar) const {
		return self() + self().fromScalar(scalar);
	}
	Derived operator-(float scalar) const {
		return self() - self().fromScalar(scalar);
	}
	Derived operator*(float scalar) const {
		return self() * self().fromScalar(scalar);
	}
	Derived operator/(float scalar) const {
		return self() / self().fromScalar(scalar);
	}
	auto operator<=>(const Derived& other) const {
		return self() <=> other.Magnitude();
	}
	auto operator<=>(float scalar) const {
		return self().MagnitudeSquared() <=> scalar * scalar;
	}
	Derived Abs() {
		return self() * self().Sign();
	}
	Derived Ceil() {
		return -(-self().Floor());
	}
	Derived Round() {
		return (self() + 0.5f).Floor();
	}
protected:
	const Derived& self() const {
		return static_cast<const Derived&>(*this);
	}
	BaseVector() = default;
};
template<typename Derived>
Derived operator+(float scalar, const BaseVector<Derived>& vector) {
	return static_cast<const Derived&>(vector) + scalar;
}
template<typename Derived>
Derived operator-(float scalar, const BaseVector<Derived>& vector) {
	return static_cast<const Derived&>(vector) - scalar;
}
template<typename Derived>
Derived operator*(float scalar, const BaseVector<Derived>& vector) {
	return static_cast<const Derived&>(vector) * scalar;
}
template<typename Derived>
Derived operator/(float scalar, const BaseVector<Derived>& vector) {
	return static_cast<const Derived&>(vector) / scalar;
}
template<typename Derived>
Derived operator<=>(float scalar, const BaseVector<Derived>& vector) {
	return static_cast<const Derived&>(vector) <=> scalar;
}
export struct Vector3 : BaseVector<Vector3> {
	using BaseVector<Vector3>::Min;
	using BaseVector<Vector3>::Max;
	using BaseVector<Vector3>::operator+;
	using BaseVector<Vector3>::operator-;
	using BaseVector<Vector3>::operator*;
	using BaseVector<Vector3>::operator/;
	float X, Y, Z;
	static const Vector3 zero;
	static const Vector3 one;
	static const Vector3 xAxis;
	static const Vector3 yAxis;
	static const Vector3 zAxis;
	Vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
	Vector3 fromScalar(float value) const {
		return Vector3{value, value, value};
	}
	float Magnitude() const {
		return sqrt(X * X + Y * Y + Z * Z);
	}
	float MagnitudeSquared() const {
		return X * X + Y * Y + Z * Z;
	}
	float Sum() const {
		return X + Y + Z;
	}
	Vector3 Cross(const Vector3& other) const {
		return Vector3{
			Y * other.Z - Z * other.Y,
			Z * other.X - X * other.Z,
			X * other.Y - Y * other.X
		};
	}
	float Angle(const Vector3& other, const Vector3& axis) const {
		Vector3 a = self().Unit();
		Vector3 b = other.Unit();
		Vector3 n = axis.Unit();
		return atan2(n.Dot(a.Cross(b)), a.Dot(b));
	}
	Vector3 Max(const Vector3& other) const {
		return Vector3{max(X, other.X), max(Y, other.Y), max(Z, other.Z)};
	}
	Vector3 Min(const Vector3& other) const {
		return Vector3{min(X, other.X), min(Y, other.Y), min(Z, other.Z)};
	}
	float Max() const {
		return max({X, Y, Z});
	}
	float Min() const {
		return min({X, Y, Z});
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
	Vector3 Floor() const {
		return Vector3{floor(X), floor(Y), floor(Z)};
	}
	Vector3 Sign() const {
		return Vector3{sign(X), sign(Y), sign(Z)};
	}
};
const Vector3 Vector3::zero = {0.0f, 0.0f, 0.0f};
const Vector3 Vector3::one = {1.0f, 1.0f, 1.0f};
const Vector3 Vector3::xAxis = {1.0f, 0.0f, 0.0f};
const Vector3 Vector3::yAxis = {0.0f, 1.0f, 0.0f};
const Vector3 Vector3::zAxis = {0.0f, 0.0f, 1.0f};
export struct Vector2 : BaseVector<Vector2> {
	using BaseVector<Vector2>::Min;
	using BaseVector<Vector2>::Max;
	using BaseVector<Vector2>::operator+;
	using BaseVector<Vector2>::operator-;
	using BaseVector<Vector2>::operator*;
	using BaseVector<Vector2>::operator/;
	float X, Y;
	static const Vector2 zero;
	static const Vector2 one;
	static const Vector2 xAxis;
	static const Vector2 yAxis;
	Vector2(float x, float y) : X(x), Y(y) {}
	Vector2 fromScalar(float value) const {
		return Vector2{value, value};
	}
	float Magnitude() const {
		return sqrt(X * X + Y * Y);
	}
	float MagnitudeSquared() const {
		return X * X + Y * Y;
	}
	float Sum() const {
		return X + Y;
	}
	float Cross(const Vector2& other) const {
		return X * other.Y - Y * other.X;
	}
	float Angle(const Vector2& other) const {
		return atan2(self().Cross(other), self().Dot(other));
	}
	Vector2 Max(const Vector2& other) const {
		return Vector2{max(X, other.X), max(Y, other.Y)};
	}
	Vector2 Min(const Vector2& other) const {
		return Vector2{min(X, other.X), min(Y, other.Y)};
	}
	float Max() const {
		return max(X, Y);
	}
	float Min() const {
		return min(X, Y);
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
	Vector2 Floor() const {
		return Vector2{floor(X), floor(Y)};
	}
	Vector2 Sign() const {
		return Vector2{sign(X), sign(Y)};
	}
};
const Vector2 Vector2::zero = {0.0f, 0.0f};
const Vector2 Vector2::one = {1.0f, 1.0f};
const Vector2 Vector2::xAxis = {1.0f, 0.0f};
const Vector2 Vector2::yAxis = {0.0f, 1.0f};
export struct MeshVertex {
	Vector3 position;
	Vector3 normal;
	// Vector2 textureCoordinates;
	// MeshVertex(Vector3 POS, Vector3 NORM, Vector2 UV) : position(POS), normal(NORM.Unit()), textureCoordinates(UV) {}
};
