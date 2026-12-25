#ifndef BEZIER_PATH_H
#define BEZIER_PATH_H

#include <gmtl/Point.h>
#include <string>
#include <vector>

// Keyframes for the Bezier animation of the CMPS 415 version (params.txt).
// Each keyframe has an emitter position, an attractor position, and an attractor mass (k1).
//
// The animation is a closed, C1-continuous curve: a uniform quadratic B-spline with the
// keyframes as control points. Segment i is the quadratic Bezier curve from the midpoint of
// keyframes i and i+1, toward keyframe i+1, to the midpoint of keyframes i+1 and i+2.
// The curve does not go through the keyframes, but stays inside their convex hull.
class BezierPath{
	public:
		static const int VALUES_PER_KEYFRAME = 7;

		BezierPath();

		// reads keyframes from a file: VALUES_PER_KEYFRAME numbers on each line.
		// Ignores empty lines and lines that start with '#'. Returns false if there is
		// no keyframe or a line is not correct; the old keyframes are then kept.
		bool		load(const char * filename, std::string &error);
		bool		is_loaded();
		int		get_count();

		// s is the position on the curve: segment floor(s), parameter s - floor(s).
		// s wraps around, so the curve is closed with get_count() segments.
		gmtl::Point3f	get_emitter(float s);
		gmtl::Point3f	get_attractor(float s);
		float		get_mass(float s);

		gmtl::Point3f	get_emitter_keyframe(int index);
		gmtl::Point3f	get_attractor_keyframe(int index);

	private:
		float		value_at(int column, float s);

		std::vector< std::vector<float> >	keyframes;
};

#endif
