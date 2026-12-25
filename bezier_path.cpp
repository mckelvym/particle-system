#include "bezier_path.h"
#include <cmath>
#include <fstream>
#include <sstream>

using namespace std;

BezierPath::BezierPath(){
}

bool BezierPath::load(const char * filename, string &error){
	ifstream fin(filename);
	if(!fin){
		error = string("cannot open ") + filename;
		return false;
	}

	vector< vector<float> > loaded;
	string line;
	int line_number = 0;
	while(getline(fin, line)){
		line_number++;
		size_t first = line.find_first_not_of(" \t\r");
		if(first == string::npos || line[first] == '#')
			continue;

		istringstream values(line);
		vector<float> keyframe;
		float v;
		while(values >> v)
			keyframe.push_back(v);
		if((int)keyframe.size() != VALUES_PER_KEYFRAME || !values.eof()){
			ostringstream message;
			message << filename << ":" << line_number << ": need " << VALUES_PER_KEYFRAME << " numbers";
			error = message.str();
			return false;
		}
		loaded.push_back(keyframe);
	}

	if(loaded.empty()){
		error = string(filename) + ": no keyframes";
		return false;
	}
	keyframes = loaded;
	return true;
}

bool BezierPath::is_loaded(){
	return !keyframes.empty();
}

int BezierPath::get_count(){
	return (int)keyframes.size();
}

float BezierPath::value_at(int column, float s){
	int n = (int)keyframes.size();
	float base = floor(s);
	float t = s - base;
	int i = ((int)base % n + n) % n;

	float k0 = keyframes[i][column];
	float k1 = keyframes[(i + 1) % n][column];
	float k2 = keyframes[(i + 2) % n][column];

	// quadratic Bezier curve: midpoint(k0, k1), k1, midpoint(k1, k2)
	float start = (k0 + k1) / 2.0f;
	float end = (k1 + k2) / 2.0f;
	return (1 - t)*(1 - t)*start + 2*t*(1 - t)*k1 + t*t*end;
}

gmtl::Point3f BezierPath::get_emitter(float s){
	return gmtl::Point3f(value_at(0, s), value_at(1, s), value_at(2, s));
}

gmtl::Point3f BezierPath::get_attractor(float s){
	return gmtl::Point3f(value_at(3, s), value_at(4, s), value_at(5, s));
}

float BezierPath::get_mass(float s){
	return value_at(6, s);
}

gmtl::Point3f BezierPath::get_emitter_keyframe(int index){
	return gmtl::Point3f(keyframes[index][0], keyframes[index][1], keyframes[index][2]);
}

gmtl::Point3f BezierPath::get_attractor_keyframe(int index){
	return gmtl::Point3f(keyframes[index][3], keyframes[index][4], keyframes[index][5]);
}
