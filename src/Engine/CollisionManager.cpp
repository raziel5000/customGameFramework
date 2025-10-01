#include "CollisionManager.h"
#include "ofPoint.h"
#include "ofPath.h"
#include "Shape.h"

CollisionManager::CollisionManager()
{
}

CollisionManager::~CollisionManager()
{
}

bool CollisionManager::testForShapesIntersection(Shape poly1, Shape poly2)
{
	vector<ofPolyline> polyVector1 = poly1.shape.getOutline();
	vector<ofPolyline> polyVector2 = poly2.shape.getOutline();
	bool isIntersect = false;
	float percent = 0.0;
	ofPoint point;
	for (ofPolyline& polyelem1 : polyVector1)
	{
		ofPolyline resampled1 = polyelem1.getResampledBySpacing(5);
		//point = polyelem1.getPointAtPercent(percent);

		for (const ofPolyline& polyelem2 : polyVector2)
		{
			for (const ofPoint& vertex : resampled1.getVertices())
			{
				isIntersect = polyelem2.inside(vertex);
				if (isIntersect) return true;
			}
			
		}
	}

	return false;
}

