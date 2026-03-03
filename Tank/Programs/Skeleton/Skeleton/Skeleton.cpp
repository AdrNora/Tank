//=============================================================================================
// Mintaprogram: Zöld háromszög. Ervenyes 2019. osztol.
//
// A beadott program csak ebben a fajlban lehet, a fajl 1 byte-os ASCII karaktereket tartalmazhat, BOM kihuzando.
// Tilos:
// - mast "beincludolni", illetve mas konyvtarat hasznalni
// - faljmuveleteket vegezni a printf-et kiveve
// - Mashonnan atvett programresszleteket forrasmegjeloles nelkul felhasznalni es
// - felesleges programsorokat a beadott programban hagyni!!!!!!! 
// - felesleges kommenteket a beadott programba irni a forrasmegjelolest kommentjeit kiveve
// ---------------------------------------------------------------------------------------------
// A feladatot ANSI C++ nyelvu forditoprogrammal ellenorizzuk, a Visual Studio-hoz kepesti elteresekrol
// es a leggyakoribb hibakrol (pl. ideiglenes objektumot nem lehet referencia tipusnak ertekul adni)
// a hazibeado portal ad egy osszefoglalot.
// ---------------------------------------------------------------------------------------------
// A feladatmegoldasokban csak olyan OpenGL fuggvenyek hasznalhatok, amelyek az oran a feladatkiadasig elhangzottak 
// A keretben nem szereplo GLUT fuggvenyek tiltottak.
//
// NYILATKOZAT
// ---------------------------------------------------------------------------------------------
// Nev    : Adravecz Nóra Bianka
// Neptun : B8I1YO
// ---------------------------------------------------------------------------------------------
// ezennel kijelentem, hogy a feladatot magam keszitettem, es ha barmilyen segitseget igenybe vettem vagy
// mas szellemi termeket felhasznaltam, akkor a forrast es az atvett reszt kommentekben egyertelmuen jeloltem.
// A forrasmegjeloles kotelme vonatkozik az eloadas foliakat es a targy oktatoi, illetve a
// grafhazi doktor tanacsait kiveve barmilyen csatornan (szoban, irasban, Interneten, stb.) erkezo minden egyeb
// informaciora (keplet, program, algoritmus, stb.). Kijelentem, hogy a forrasmegjelolessel atvett reszeket is ertem,
// azok helyessegere matematikai bizonyitast tudok adni. Tisztaban vagyok azzal, hogy az atvett reszek nem szamitanak
// a sajat kontribucioba, igy a feladat elfogadasarol a tobbi resz mennyisege es minosege alapjan szuletik dontes.
// Tudomasul veszem, hogy a forrasmegjeloles kotelmenek megsertese eseten a hazifeladatra adhato pontokat
// negativ elojellel szamoljak el es ezzel parhuzamosan eljaras is indul velem szemben.
//=============================================================================================
#include "framework.h"

GPUProgram gpuProgram; // vertex and fragment shaders
unsigned int vao;	   // virtual world on the GPU
const float epsilon = 0.0001f;
vec3 p = vec3(0, 0, 0);
float alpha = 0;
long time = 0;
float speed1 = 0;
float speed2 = 0;
float v = 0;
float tav = 1.5;
float szogsebesseg = 0;


float max1(float a, float b) {
	if (a > b) {
		return a;
	}
	else return b;
}

float min1(float a, float b) {
	if (a < b) {
		return a;
	}
	else return b;
}

class MyTexture {
public:
	vec3 ka;
	vec3 kd;
	vec3 ks;
	float shininess;
public:
	MyTexture(vec3 kd1, vec3 ks1, vec3 ka1, float shininess1 ) : kd(kd1), ks(ks1), ka(ka1), shininess(shininess1) {};
};

std::vector<MyTexture*> texturetomb = std::vector<MyTexture*>();

vec3 kd1(0.4f, 0.4f, 0.4f);
vec3 ks1(1, 1, 1);
vec3 ka1(0.2, 0.2, 0.2);
int shininess = 5;
MyTexture* acel = new MyTexture(kd1, ks1, ka1, shininess);

vec3 kd2(0.0f, 0.1f, 0.3f);
vec3 ks2(2, 2, 2);
MyTexture* blue = new MyTexture(kd2, ks2, 1, 50);


vec3 kd3(0.3f, 0.0f, 0.2f);
vec3 ks3(2, 2, 2);
MyTexture* magenta = new MyTexture(kd3, ks3, 2, 20);

struct Hit {
	float t;
	vec3 position, normal;
	MyTexture* texture;
	Hit() { t = -1; }
};

struct Ray {
	vec3 start, dir;
	Ray(vec3 _start, vec3 _dir) { start = _start; dir = normalize(_dir); }
};

class Intersectable {
protected:
	MyTexture* texture;
public:
	virtual Hit intersect(const Ray& ray) = 0;

	virtual void Forgat(float angle, vec3 w) {
		RotationMatrix(angle, w);
	}

	virtual void Eltol(vec3 w) {
	}

	virtual void EltolMarad(vec3 w) {

	}

	virtual void ForgatMarad(float angle, vec3 w) {

	}
};

class Triangle : public Intersectable {
protected:
	vec3 a;
	vec3 b;
	vec3 c;
	vec3 a_;
	vec3 b_;
	vec3 c_;
	MyTexture* material;
	
public:
	Triangle(vec3 _a, vec3 _b, vec3 _c, MyTexture* _material): a_(_a), b_(_b), c_(_c), material(_material) {}

	Hit intersect(const Ray& ray) {
		Hit hit;
		vec3 n = cross(b - a, c - a);
		float t = dot((a - ray.start), n) / dot(ray.dir, n);
		if (t < 0) return hit;
		vec3 p = ray.start + ray.dir * t;
		float q1 = dot(cross(b - a, p - a), n);
		float q2 = dot(cross(c - b, p - b), n);
		float q3 = dot(cross(a - c, p - c), n);
		if (q1 > 0 && q2 > 0 && q3 > 0) {
			hit.t = t;
			hit.normal = normalize(n);
			hit.position = ray.start + ray.dir * t;
			hit.texture = material;
		}
		return hit;
	}

	virtual void Forgat(float angle, vec3 w) {
		mat4 rot = RotationMatrix(angle, w);

		vec4 a4 = vec4(a_.x, a_.y, a_.z, 1) * rot;
		a = vec3(a4.x, a4.y, a4.z);

		vec4 b4 = vec4(b_.x, b_.y, b_.z, 1) * rot;
		b = vec3(b4.x, b4.y, b4.z);

		vec4 c4 = vec4(c_.x, c_.y, c_.z, 1) * rot;
		c = vec3(c4.x, c4.y, c4.z);
	}

	virtual void ForgatMarad(float angle, vec3 w) {
		mat4 rot = RotationMatrix(angle, w);

		vec4 a4 = vec4(a.x, a.y, a.z, 1) * rot;
		a = vec3(a4.x, a4.y, a4.z);

		vec4 b4 = vec4(b.x, b.y, b.z, 1) * rot;
		b = vec3(b4.x, b4.y, b4.z);

		vec4 c4 = vec4(c.x, c.y, c.z, 1) * rot;
		c = vec3(c4.x, c4.y, c4.z);
	}

	virtual void Eltol(vec3 w) {
		mat4 trans = TranslateMatrix(w);

		vec4 a4 = vec4(a.x, a.y, a.z, 1) * trans;
		a = vec3(a4.x, a4.y, a4.z);

		vec4 b4 = vec4(b.x, b.y, b.z, 1) * trans;
		b = vec3(b4.x, b4.y, b4.z);

		vec4 c4 = vec4(c.x, c.y, c.z, 1) * trans;
		c = vec3(c4.x, c4.y, c4.z);
	}

	virtual void EltolMarad(vec3 w) {
		mat4 trans = TranslateMatrix(w);

		vec4 a4 = vec4(a_.x, a_.y, a_.z, 1) * trans;
		a = vec3(a4.x, a4.y, a4.z);

		vec4 b4 = vec4(b_.x, b_.y, b_.z, 1) * trans;
		b = vec3(b4.x, b4.y, b4.z);

		vec4 c4 = vec4(c_.x, c_.y, c_.z, 1) * trans;
		c = vec3(c4.x, c4.y, c4.z);
	}
};

class MyRectangle : public Intersectable {
protected:
	vec3 a;
	vec3 b;
	vec3 c;
	vec3 d;
	MyTexture* texture;
	std::vector<Intersectable*> objects = std::vector<Intersectable*>();
public:
	MyRectangle(vec3 a1, vec3 b1, vec3 c1, vec3 d1, MyTexture* texture1) : a(a1), b(b1), c(c1), d(d1), texture(texture1) {
		Triangle* t1 = new Triangle(a1, b1, c1, texture1);
		objects.push_back(t1);
		t1->EltolMarad(vec3(0, 0, 0));

		Triangle* t2 = new Triangle(c1, d1, b1, texture1);
		objects.push_back(t2);
		t2->EltolMarad(vec3(0, 0, 0));
	}

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		RotationMatrix(angle, w);
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
	}

	virtual void ForgatMarad(float angle, vec3 w) {
		RotationMatrix(angle, w);
		for (Intersectable* object : objects) {
			object->ForgatMarad(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
	}
};

class Cylinder : public Intersectable {
protected:
	vec3 base_point;
	vec3 base_point_;
	float radius;
	float height;
	MyTexture* texture;
public:
	vec3 axis;

	Cylinder(vec3 base_point1, float radius1, float height1, vec3 axis1, MyTexture* texture1) : base_point_(base_point1), radius(radius1), height(height1), axis(normalize(axis1)), texture(texture1) {};

	Hit intersect(const Ray& ray) {
		Hit hit;
		vec3 oc = ray.start - base_point;
		vec3 direction = ray.dir;

		vec3 dir_proj = direction - dot(direction, axis) * axis;

		float a = dot(dir_proj, dir_proj);
		float b = 2 * dot(oc - dot(oc, axis) * axis, dir_proj);
		float c = dot(oc - dot(oc, axis) * axis, oc - dot(oc, axis) * axis) - radius * radius;
		float discriminant = b * b - 4 * a * c;

		if (discriminant >= 0) {
			float t1 = (-b - sqrt(discriminant)) / (2 * a);
			float t2 = (-b + sqrt(discriminant)) / (2 * a);
			float t = min1(t1, t2);

			float y = dot(ray.start + t * direction - base_point, axis);
			if (y >= 0 && y <= height) {
				hit.t = t;
				vec3 normal = normalize(ray.start + t * direction - base_point - y * axis);
				hit.normal = normal;
				hit.position = ray.start + t * direction;
				hit.texture = texture;
				return hit;
			}
			t = t2;
			y = dot(ray.start + t * direction - base_point, axis);
			if (y >= 0 && y <= height) {
				hit.t = t;
				vec3 normal = normalize(ray.start + t * direction - base_point - y * axis);
				hit.normal = normal;
				hit.position = ray.start + t * direction;
				hit.texture = texture;
				return hit;
			}
		}
		return hit;
	}

	virtual void Forgat(float angle, vec3 w) {
		mat4 rot = RotationMatrix(angle, w);
		vec4 axis2 = vec4(axis.x, axis.y, axis.z, 1) * rot;
		axis = normalize(vec3(axis2.x, axis2.y, axis2.z));
		vec4 base_point2 = vec4(base_point.x, base_point.y, base_point.z, 1) * rot;
		base_point = vec3(base_point2.x, base_point2.y, base_point2.z);
	}

	virtual void Eltol(vec3 w) {
		mat4 trans = TranslateMatrix(w);

		vec4 base_point4 = vec4(base_point_.x, base_point_.y, base_point_.z, 1) * trans;
		base_point = vec3(base_point4.x, base_point4.y, base_point4.z);
	}

};

class Circle : public Intersectable {
protected:
	vec3 base_point;
	vec3 base_point_;
	vec3 normal;
	float radius;
	MyTexture* texture;
public:
	Circle(vec3 base_point1, float radius1, vec3 normal1, MyTexture* texture1) : base_point_(base_point1), radius(radius1), normal(normal1), texture(texture1) {};

	Hit intersect(const Ray& ray) {
		Hit hit;
		float denom = dot(ray.dir, normal);

		if (abs(denom) < epsilon) {
			return hit; 
		}

		float t = dot(base_point - ray.start, normal) / denom;

		if (t < 0) {
			return hit;
		}

		vec3 intersection_point = ray.start + t * ray.dir;
		if (length(intersection_point - base_point) > radius) return hit;
		hit.t = t;
		hit.position = intersection_point;
		hit.normal = normal;
		hit.texture = texture;

		return hit;
	}

	virtual void Eltol(vec3 w) {
		mat4 trans = TranslateMatrix(w);

		vec4 base_point4 = vec4(base_point_.x, base_point_.y, base_point_.z, 1) * trans;
		base_point = vec3(base_point4.x, base_point4.y, base_point4.z);
	}

};

class Plane : public Intersectable {
protected:
	vec3 point; 
	vec3 normal;  
	MyTexture* texture;
public:
	Plane(vec3 _point, vec3 _normal, MyTexture* _material) {
		point = _point;
		normal = normalize(_normal);
		texture = _material;
	}

	Hit intersect(const Ray& ray) {
		Hit hit;
		float denom = dot(ray.dir, normal);

		if (abs(denom) < epsilon) {
			return hit;
		}

		float t = dot(point - ray.start, normal) / denom;

		if (t < 0) {
			return hit;
		}

		vec3 intersection_point = ray.start + t * ray.dir;

		hit.t = t;
		hit.position = intersection_point;
		hit.normal = normal;
		int index = floor(abs(sinf(hit.position.x + hit.position.y)) * 100);
		hit.texture = texturetomb[index];

		return hit;
	}
};


class Jobboldalilanc : public Intersectable {
	MyTexture* texture;
	float tav;
	float koriv;
	float lanctalp;
	float lancszemek;
	std::vector<Intersectable*> objects;
	std::vector<Intersectable*> eleje;
	std::vector<Intersectable*> vege;
	std::vector<Intersectable*> also;
	std::vector<Intersectable*> felso;
public:
	Jobboldalilanc(MyTexture* texture1) : texture(texture1){
		tav = 2 - 0.6;
		koriv = 0.3 * M_PI;
		lanctalp = 2 * tav + 2 * koriv;
		lancszemek = round(lanctalp / 0.15);
		float k = (time * speed1) / 0.15;
		float tavolsag = (time * speed1) - k;
		for (float i = 0; i < round(tav / 0.15); i += 1.0) {
			MyRectangle* f = new MyRectangle(vec3(0.55, (tavolsag + i * 0.15) + -0.6, 0.6), vec3(0.95, (tavolsag + i * 0.15) + -0.6, 0.6), vec3(0.55, (tavolsag + i * 0.15) + -0.55, 0.6), vec3(0.95, (tavolsag + i * 0.15) + -0.55, 0.6), acel);
			objects.push_back(f);
			felso.push_back(f);
		}
		for (float i = 0; i < round(tav / 0.15); i += 1.0) {
			MyRectangle* a = new MyRectangle(vec3(0.55, (tavolsag + i * 0.15) + -0.6, 0), vec3(0.95, (tavolsag + i * 0.15) + -0.6, 0), vec3(0.55, (tavolsag + i * 0.15) + -0.55, 0), vec3(0.95, (tavolsag + i * 0.15) + -0.55, 0), acel);
			objects.push_back(a);
			felso.push_back(a);
		}
		for (float i = 1; i < round(koriv / 0.15) * 2; i += 1.0) {
			float beta = (((i - 1) + i * 2) * M_PI) / 36;
			float beta2 = (((i - 1) + (i - 1) * 2) * M_PI) / 36;
			vec3 a = vec3(-0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			vec3 b = vec3(-0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 c = vec3(0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 d = vec3(0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			MyRectangle* t = new MyRectangle(b, a, c, d, acel);
			objects.push_back(t);
			vege.push_back(t);
			t->Eltol(vec3(0.75, 0.7, 0.3));

		}
		for (float i = 1; i < round(koriv / 0.15) * 2; i += 1.0) {
			float beta = ((((i - 1) + i * 2) * M_PI) / 36) + M_PI;
			float beta2 = ((((i - 1) + (i - 1) * 2) * M_PI) / 36) + M_PI;
			vec3 a = vec3(-0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			vec3 b = vec3(-0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 c = vec3(0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 d = vec3(0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			MyRectangle* t = new MyRectangle(b, a, c, d, acel);
			objects.push_back(t);
			eleje.push_back(t);
			t->Eltol(vec3(0.75, -0.7, 0.3));

		}
	};
	

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}	

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
		for (Intersectable* object : eleje) {
			object->Forgat(angle, w);
		}
		for (Intersectable* object : vege) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		mat4 rot = RotationMatrix(alpha, vec3(0, 0, 1));
		vec4 tmp2 = vec4(0.75, -0.7, 0.3, 1) * rot;
		vec3 tmp = vec3(tmp2.x, tmp2.y, tmp2.z);
		vec4 tmp3 = vec4(0.75, 0.7, 0.3, 1) * rot;
		vec3 tmp4 = vec3(tmp3.x, tmp3.y, tmp3.z);

		mozog(length(w));

		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
		for (Intersectable* object : eleje) {
			object->Eltol(tmp);
		}
		for (Intersectable* object : vege) {
			object->Eltol(tmp4);
		}
	}

	virtual void mozog(float tavolsag) {
		float tmp = floor(tavolsag / 0.05) * 0.05;
		float eltolas = tavolsag - tmp;
		for (Intersectable* object : also) {
			object->Eltol(vec3(0, -eltolas, 0));
		}
		for (Intersectable* object : felso) {
			object->Eltol(vec3(0, +eltolas, 0));
		}
		mat4 rot = RotationMatrix(alpha, vec3(0, 0, 1));
		vec4 tmp2 = vec4(1, 0, 0, 1) * rot;
		vec3 tmp3 = normalize(vec3(tmp2.x, tmp2.y, tmp2.z));
		for (Intersectable* object : eleje) {
			object->ForgatMarad((eltolas / 0.05) * 0.16822, tmp3);
		}
		for (Intersectable* object : vege) {
			object->ForgatMarad((-eltolas / 0.05) * 0.16822, tmp3);
		}
	}

};

class Baloldalilanc : public Intersectable {
	MyTexture* texture;
	float tav;
	float koriv;
	float lanctalp;
	float lancszemek;
	std::vector<Intersectable*> objects;
	std::vector<Intersectable*> eleje;
	std::vector<Intersectable*> vege;
public:
	Baloldalilanc(MyTexture* texture1) : texture(texture1) {
		tav = 2 - 0.6;
		koriv = 0.3 * M_PI;
		lanctalp = 2 * tav + 2 * koriv;
		lancszemek = round(lanctalp / 0.15);
		float k = (time * speed1) / 0.15;
		float tavolsag = (time * speed1) - k;
		for (float i = 0; i < round(tav / 0.15); i += 1.0) {
			objects.push_back(new MyRectangle(vec3(-0.55, (tavolsag + i * 0.15) + -0.6, 0.6), vec3(-0.95, (tavolsag + i * 0.15) + -0.6, 0.6), vec3(-0.55, (tavolsag + i * 0.15) + -0.55, 0.6), vec3(-0.95, (tavolsag + i * 0.15) + -0.55, 0.6), acel));
			objects.push_back(new MyRectangle(vec3(-0.55, (tavolsag + i * 0.15) + -0.6, 0), vec3(-0.95, (tavolsag + i * 0.15) + -0.6, 0), vec3(-0.55, (tavolsag + i * 0.15) + -0.55, 0), vec3(-0.95, (tavolsag + i * 0.15) + -0.55, 0), acel));
		}
		for (float i = 1; i < round(koriv / 0.15) * 2; i += 1.0) {
			float beta = (((i - 1) + i * 2) * M_PI) / 36;
			float beta2 = (((i - 1) + (i - 1) * 2) * M_PI) / 36;
			vec3 a = vec3(-0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			vec3 b = vec3(- 0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 c = vec3( 0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 d = vec3(0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			MyRectangle* t = new MyRectangle(b, a, c, d, acel);
			objects.push_back(t);
			vege.push_back(t);
			t->Eltol(vec3(-0.75, 0.7, 0.3));
			
		}
		for (float i = 1; i < round(koriv / 0.15) * 2; i += 1.0) {
			float beta = ((((i - 1) + i * 2) * M_PI) / 36) + M_PI;
			float beta2 = ((((i - 1) + (i - 1) * 2) * M_PI) / 36) + M_PI;
			vec3 a = vec3(-0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			vec3 b = vec3(-0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 c = vec3(0.2, sinf(beta) * 0.3, cosf(beta) * 0.3);
			vec3 d = vec3(0.2, sinf(beta2) * 0.3, cosf(beta2) * 0.3);
			MyRectangle* t = new MyRectangle(b, a, c, d, acel);
			objects.push_back(t);
			eleje.push_back(t);
			t->Eltol(vec3(-0.75, -0.7, 0.3));

		}
	};


	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
		for (Intersectable* object : eleje) {
			object->Forgat(angle, w);
		}
		for (Intersectable* object : vege) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		mat4 rot = RotationMatrix(alpha, vec3(0, 0, 1));
		vec4 tmp2 = vec4(-0.75, -0.7, 0.3, 1) * rot;
		vec3 tmp = vec3(tmp2.x, tmp2.y, tmp2.z);
		vec4 tmp3 = vec4(-0.75, 0.7, 0.3, 1) * rot;
		vec3 tmp4 = vec3(tmp3.x, tmp3.y, tmp3.z);

		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
		for (Intersectable* object : eleje) {
			object->Eltol(tmp);
		}
		for (Intersectable* object : vege) {
			object->Eltol(tmp4);
		}
	}
};

class Agyu : public Intersectable {
	MyTexture* texture;
	std::vector<Intersectable*> objects;
public:
	Cylinder* c;
	Agyu(MyTexture* texture1) : texture(texture1) {
		c = new Cylinder(vec3(0, 0, 0.9), 0.1f, 1.5f, vec3(0, -1, 0), texture1);
		objects.push_back(c);
	}
	Agyu() {};

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
	}
};

class Lovegtorony : public Intersectable {
	vec3 n = vec3(1, 0, 0);
	MyTexture* texture;
	std::vector<Intersectable*> objects;
	Agyu* a;
public:
	Lovegtorony(MyTexture* texture1) : texture(texture1){
		objects.push_back(new Cylinder(vec3(0, 0, 0.3),0.5f, 0.8f, vec3(0, 0, 1), texture1));
		objects.push_back(new Circle(vec3(0, 0, 1.1), 0.5f, vec3(0, 0, 1), texture1));
		a = new Agyu(acel);
		objects.push_back(a);
	}
	Lovegtorony() {};

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
	}

	void agyuforgatle() {
		a->Forgat((-5 * (M_PI / 180)), cross(a->c->axis, vec3(0,0,1)));
	}

	void agyuforgatfel() {
		a->Forgat((5 * (M_PI / 180)), cross(a->c->axis, vec3(0, 0, 1)));
	}
};

class Gula : public Intersectable {
	vec3 a;
	vec3 b;
	vec3 c;
	vec3 d;
	vec3 e;
	MyTexture* texture;
	std::vector<Intersectable*> objects;
public:
	Gula(vec3 a1, vec3 b1, vec3 c1, vec3 d1, vec3 e1, MyTexture* texture1) : a(a1), b(b1), c(c1), d(d1), e(e1), texture(texture1) {

		objects.push_back(new Triangle(c1, b1, a1, acel));

		objects.push_back(new Triangle(c1, d1, a1, acel));

		objects.push_back(new Triangle(c1, b1, e1, acel));

		objects.push_back(new Triangle(c1, d1, e1, acel));

		objects.push_back(new Triangle(b1, a1, e1, acel));

		objects.push_back(new Triangle(d1, a1, e1, acel));

		Forgat(0, vec3(0, 0, 1));
	};

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
	}
};

Agyu* a;
Lovegtorony* lt;


class Tank : public Intersectable{
	MyTexture* texture;
	std::vector<Intersectable*> objects;
public:
	Tank(MyTexture* texture1) : texture(texture1) {
		objects.push_back(new Gula(vec3(-0.75, -1, 0.3), vec3(0.75, -1, 0.3), vec3(0.75, 1, 0.3), vec3(-0.75, 1, 0.3), vec3(0, 0, 1.1), texture1));

		lt = new Lovegtorony(acel);

		objects.push_back(new Jobboldalilanc(acel));

		objects.push_back(new Baloldalilanc(acel));
	}

	void Lovegtoronyforgat(float angle, vec3 w) {
		lt->Forgat(angle, w);
	}

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		Hit hit = lt->intersect(ray);
		if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	Hit intersect(const Ray& ray) {
		Forgat(alpha, vec3(0, 0, 1));
		lt->Eltol(p);
		Eltol(p);
		return firstIntersect(ray);
	}

	virtual void Forgat(float angle, vec3 w) {
		for (Intersectable* object : objects) {
			object->Forgat(angle, w);
		}
	}

	virtual void Eltol(vec3 w) {
		for (Intersectable* object : objects) {
			object->Eltol(w);
		}
	}
};

class Camera {
public:
	vec3 eye, lookat, right, up;
	void set(vec3 eye1, vec3 lookat1, vec3 vup1, float fov1) {
		eye = eye1;
		lookat = lookat1;
		vec3 w = eye - lookat;
		float focus = length(w);
		right = normalize(cross(vup1, w)) * focus * tanf(fov1 / 2);
		up = normalize(cross(w, right)) * focus * tanf(fov1 / 2);
	}
	Ray getRay(int X, int Y) {
		vec3 dir = lookat + right * (2.0f * (X + 0.5f) / windowWidth - 1) + up * (2.0f * (Y + 0.5f) / windowHeight - 1) - eye;
		return Ray(eye, dir);
	}
};

Camera camera;

struct Light {
	vec3 direction;
	vec3 Le;
	Light(vec3 direction1, vec3 Le1) {
		direction = normalize(direction1);
		Le = Le1;
	}
};

Tank* tank;

class Scene {
	std::vector<Intersectable*> objects;
	std::vector<Light*> lights;
	vec3 La;
public:
	void build() {
		vec3 eye = vec3(0, 5, 1.5);
		vec3 vup = vec3(0, 0, 1);
		vec3 lookat = vec3(0, 0, 0);
		float fov = 45 * M_PI / 180;
		camera.set(eye, lookat, vup, fov);

		La = vec3(0.2f, 0.2f, 0.2f);
		vec3 lightDirection(1, 2, 3), Le(1, 1, 1);
		lights.push_back(new Light(lightDirection, Le));

		tank = new Tank(acel);
		objects.push_back(tank);		

		objects.push_back(new Plane(vec3(0, 0, 0), vec3(0, 0, 1), magenta));

		for (int i = 0; i < 20; i++) {
			Cylinder* c = new Cylinder(vec3(0, 0, 0), 0.1f, 1.5f, vec3(0, 0, 1), magenta);
			objects.push_back(c);
			c->Eltol(vec3(rand() % 15 - 7.5, rand() % 15 - 7.5, 0));
		}

		

		
	}

	void render(std::vector<vec4>& image) {
		for (unsigned int Y = 0; Y < windowHeight; Y++) {
#pragma omp parallel for
			for (unsigned int X = 0; X < windowWidth; X++) {
				vec3 color = trace(camera.getRay(X, Y), 4);
				image[Y * windowWidth + X] = vec4(color.x, color.y, color.z, 1);
			}
		}
	}

	Hit firstIntersect(Ray ray) {
		Hit bestHit;
		for (Intersectable* object : objects) {
			Hit hit = object->intersect(ray);
			if (hit.t > 0 && (bestHit.t < 0 || hit.t < bestHit.t))  bestHit = hit;
		}
		if (dot(ray.dir, bestHit.normal) > 0) bestHit.normal = bestHit.normal * (-1);
		return bestHit;
	}

	bool shadowIntersect(Ray ray) {
		for (Intersectable* object : objects) if (object->intersect(ray).t > 0) return true;
		return false;
	}

	vec3 trace(Ray ray, int depth = 0) {
		vec3 outRadiance(0, 0, 0);
		vec3 weight(1, 1, 1);
		if (depth == 0) {
			return outRadiance + weight * La;
		}
		for (int i = 0; i < depth; i++) {
			Hit hit = firstIntersect(ray);
			if (hit.t < 0) return outRadiance + weight * La;
				if (hit.t < 0) return outRadiance + weight * La;
				outRadiance = outRadiance + weight * hit.texture->ka * La;
				for (Light* light : lights) {
					Ray shadowRay(hit.position + hit.normal * epsilon, light->direction);
					float cosTheta = dot(hit.normal, light->direction);
					if (cosTheta > 0 && !shadowIntersect(shadowRay)) {
						outRadiance = outRadiance + weight * light->Le * hit.texture->kd * cosTheta;
						vec3 halfway = normalize(-ray.dir + light->direction);
						float cosDelta = dot(hit.normal, halfway);
						if (cosDelta > 0) outRadiance = outRadiance + weight * light->Le * hit.texture->ks * powf(cosDelta, hit.texture->shininess);
					}
				}
				return outRadiance;
		}
		return outRadiance + weight * La;
	}
};

	Scene scene;

	// vertex shader in GLSL
	const char* vertexSource = R"(
	#version 330
    precision highp float;

	layout(location = 0) in vec2 cVertexPosition;	// Attrib Array 0
	out vec2 texcoord;

	void main() {
		texcoord = (cVertexPosition + vec2(1, 1))/2;							// -1,1 to 0,1
		gl_Position = vec4(cVertexPosition.x, cVertexPosition.y, 0, 1); 		// transform to clipping space
	}
)";

	// fragment shader in GLSL
	const char* fragmentSource = R"(
	#version 330
    precision highp float;

	uniform sampler2D textureUnit;
	in  vec2 texcoord;			// interpolated texture coordinates
	out vec4 fragmentColor;		// output that goes to the raster memory as told by glBindFragDataLocation

	void main() {
		fragmentColor = texture(textureUnit, texcoord); 
	}
)";

	class FullScreenTexturedQuad {
		unsigned int vao;	// vertex array object id and texture id
		Texture texture;
	public:
		FullScreenTexturedQuad(int windowWidth, int windowHeight, std::vector<vec4>& image)
			: texture(windowWidth, windowHeight, image)
		{
			glGenVertexArrays(1, &vao);	// create 1 vertex array object
			glBindVertexArray(vao);		// make it active

			unsigned int vbo;		// vertex buffer objects
			glGenBuffers(1, &vbo);	// Generate 1 vertex buffer objects

			// vertex coordinates: vbo0 -> Attrib Array 0 -> vertexPosition of the vertex shader
			glBindBuffer(GL_ARRAY_BUFFER, vbo); // make it active, it is an array
			float vertexCoords[] = { -1, -1,  1, -1,  1, 1,  -1, 1 };	// two triangles forming a quad
			glBufferData(GL_ARRAY_BUFFER, sizeof(vertexCoords), vertexCoords, GL_STATIC_DRAW);	   // copy to that part of the memory which is not modified 
			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, NULL);     // stride and offset: it is tightly packed
		}

		void Draw() {
			glBindVertexArray(vao);
			gpuProgram.setUniform(texture, "textureUnit");
			glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		}
	};

	FullScreenTexturedQuad* fullScreenTexturedQuad;

	void onInitialization() {
		glViewport(0, 0, windowWidth, windowHeight);
		scene.build();
		for (float i = 0; i < 120.0; i = i + 1.0) {
			texturetomb.push_back(new MyTexture(vec3(i/100.0, 1.0, 0.0), vec3(i / 100.0, 1.0, 0.0), vec3(i / 100.0, 1.0, 0.0), 0));
		}
		gpuProgram.create(vertexSource, fragmentSource, "fragmentColor");
	}

	void onDisplay() {
		std::vector<vec4> image(windowWidth * windowHeight);
		long timeStart = glutGet(GLUT_ELAPSED_TIME);
		scene.render(image);
		long timeEnd = glutGet(GLUT_ELAPSED_TIME);
		delete fullScreenTexturedQuad;
		fullScreenTexturedQuad = new FullScreenTexturedQuad(windowWidth, windowHeight, image);
		fullScreenTexturedQuad->Draw();
		glutSwapBuffers();
	}

	void onKeyboard(unsigned char key, int pX, int pY) {
		if (key == 'w') {
			lt->agyuforgatfel();
		}
		if (key == 's') {
			lt->agyuforgatle();
		}
		if (key == 'b') {
			tank->Lovegtoronyforgat((15 * (M_PI / 180)), vec3(0, 0, 1));
		}
		if (key == 'n') {
			tank->Lovegtoronyforgat((-15 * (M_PI / 180)), vec3(0, 0, 1));
		}
		if (key == 'o') {
			speed1 += 0.1;
			szogsebesseg = (speed1 - speed2) / tav;
			alpha = alpha + (szogsebesseg * time);
			v = (speed1 + speed2) / 2;
		}
		if (key == 'l') {
			speed1 -= 0.1;
			szogsebesseg = (speed1 - speed2) / tav;
			alpha = alpha + (szogsebesseg * time);
			v = (speed1 + speed2) / 2;
		}
		if (key == 'q') {
			speed2 += 0.1;
			szogsebesseg = (speed1 - speed2) / tav;
			alpha = alpha + (szogsebesseg * time);
			v = (speed1 + speed2) / 2;
		}
		if (key == 'a') {
			speed2 -= 0.1;
			szogsebesseg = (speed1 - speed2) / tav;
			alpha = alpha + (szogsebesseg * time);
			v = (speed1 + speed2) / 2;
		}
	}

	// Key of ASCII code released
	void onKeyboardUp(unsigned char key, int pX, int pY) {

	}

	// Mouse click event
	void onMouse(int button, int state, int pX, int pY) {
	}

	// Move mouse with key pressed
	void onMouseMotion(int pX, int pY) {
	}

	unsigned long lasttime = glutGet(GLUT_ELAPSED_TIME);
	// Idle event indicating that some time elapsed: do animation here
	void onIdle(){
		lasttime = glutGet(GLUT_ELAPSED_TIME) - lasttime;
		if (lasttime < 0) {
			return;
		}
		time = lasttime / 1000000000;
		vec3 h = normalize(vec3(-sinf(alpha), -cosf(alpha), 0));
		p = p + h * (time * v);

		mat4 rot = RotationMatrix(alpha, vec3(0, 0, 1));
		vec4 axis2 = vec4(0, 5, 1.5, 1) * rot;
		camera.lookat = p;
		camera.eye = vec3(axis2.x, axis2.y, axis2.z) + p;
		glutPostRedisplay();
	}



