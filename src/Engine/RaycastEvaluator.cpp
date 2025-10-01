#include "RaycastEvaluator.h"
#include "ofMatrix4x4.h"
#include "Shape3D.h"


RaycastEvaluator::RaycastEvaluator()
{
}

RaycastEvaluator::~RaycastEvaluator()
{
}

bool RaycastEvaluator::simpleRaycastCollisionCheckByVelocity(Shape3D& colliderShape3D, Shape3D& collidedShape3D)
{
	vector<RaycastEvaluator::reboundStruct> structVector;
	vector<ofMeshFace> facesVector(collidedShape3D.getPrimitive().getMeshPtr()->getUniqueFaces());
	for (const ofMeshFace& face : facesVector)
	{

		reboundStruct reboundPoint = rayIntersectsTriangle(collidedShape3D, colliderShape3D.location, colliderShape3D.velocity, RaycastEvaluator::triangle(ofPoint(face.getVertex(0)), ofPoint(face.getVertex(1)), ofPoint(face.getVertex(2))));
		
		if (reboundPoint.valid)	return true;
	}
	return false;
}

std::vector<RaycastEvaluator::reboundStruct> RaycastEvaluator::calculateAllIntersectionsByVelocity(Shape3D& colliderShape3D, Shape3D& collidedShape3D)
{
	vector<RaycastEvaluator::reboundStruct> structVector;
	vector<ofMeshFace> facesVector(collidedShape3D.getPrimitive().getMeshPtr()->getUniqueFaces());
	for (const ofMeshFace& face : facesVector)
	{
				
		reboundStruct reboundPoint = rayIntersectsTriangle(collidedShape3D, colliderShape3D.location, colliderShape3D.velocity, RaycastEvaluator::triangle (ofPoint(face.getVertex(0)), ofPoint(face.getVertex(1)), ofPoint(face.getVertex(2))));
		
		if (reboundPoint.valid) structVector.push_back(reboundPoint);
	}
	return structVector;
}


ofPoint RaycastEvaluator::calculatePointToFaceDistance(ofMatrix4x4& matrix, ofPoint& point, ofMeshFace& face)
{
	ofPoint planePoint(matrix * ofPoint(face.getVertex(0)));
	ofPoint productPoint(matrix * ofPoint(face.getFaceNormal()) * (point - planePoint));
	productPoint.set(abs(productPoint.x), abs(productPoint.y), abs(productPoint.z));
	ofPoint faceNormal(matrix * ofPoint(face.getFaceNormal()));
	float length = faceNormal.length();
	ofPoint distance = productPoint / length;
	return distance;
}


// This method is called in a loop for every face of the pointed mesh.
// By having position and velocity of collider mesh, it tests intersection with a given face in 3D space.
// I'm implementing the Möller–Trumbore ray–triangle intersection.
RaycastEvaluator::reboundStruct RaycastEvaluator::rayIntersectsTriangle(Shape3D& collidedShape, ofPoint& rayOrigin, ofPoint& rayDirection, RaycastEvaluator::triangle triangle)
{
		RaycastEvaluator::reboundStruct reboundPoint;

		ofMesh mesh;
		mesh.setMode(OF_PRIMITIVE_TRIANGLES);
		// Here we add the triangle vertices.
		mesh.addVertex(triangle.x);
		mesh.addVertex(triangle.y);
		mesh.addVertex(triangle.z);
		//here we connect the vertices to make a triangle face
		mesh.addIndex(0); 
		mesh.addIndex(1); 
		mesh.addIndex(2);
		// Adjust the test mesh with the actual collided shape global transform.
		of3dPrimitive plane(mesh);
		plane.setParent(collidedShape.getPrimitive());
		plane.resetTransform();
		triangle.x.set(ofPoint(plane.getMesh().getVertex(0))* ofMatrix4x4(plane.getGlobalTransformMatrix()));
		triangle.y.set(ofPoint(plane.getMesh().getVertex(1))* ofMatrix4x4(plane.getGlobalTransformMatrix()));
		triangle.z.set(ofPoint(plane.getMesh().getVertex(2))* ofMatrix4x4(plane.getGlobalTransformMatrix()));

		ofPoint edge1 = triangle.y - triangle.x;
		ofPoint edge2 = triangle.z - triangle.x;
		ofPoint h = rayDirection.getCrossed(edge2);

		float a = edge1.dot(h);


		// If 'a' is close to zero the ray is parallel to the triangle's plane.
		if (a > -EPSILON && a < EPSILON)
		{
			return reboundPoint; 
		}

		float f = 1.0f / a;
		ofPoint s = rayOrigin - triangle.x;

		float u = f * s.dot(h);

		if (u < 0.0f || u > 1.0f)
		{
			return reboundPoint;
		}

		ofPoint q = s.getCrossed(edge1);
		float v = f * rayDirection.dot(q);

		if (v < 0.0f || u + v > 1.0f)
		{
			return reboundPoint;
		}

		float t = f * edge2.dot(q);


		// Intersection is on front of origin.
		// This avoids cases in which the intersection is behind the origin and avoids self-intersection when the ray starts exactly on the surface.
		if (t > EPSILON)
		{ 
			reboundStruct reboundPoint;
			ofPoint edge1(triangle.y - triangle.x);
			ofPoint edge2(triangle.z - triangle.x);
			ofPoint normal(edge1.getCrossed(edge2).getNormalized());
			reboundPoint.normal.set(normal);
			reboundPoint.location.set(rayOrigin + t * rayDirection);
			reboundPoint.valid = true;
			return reboundPoint;
		}
		// Intersection is behind the origin, so it returns an invalid struct.
		else return reboundPoint;
}

ofPoint RaycastEvaluator::reboundVectorResolver(const ofPoint& direction, const ofPoint& normal)
{
	float dotProduct = direction.dot(normal);
	return direction - normal * (2 * dotProduct);
}
