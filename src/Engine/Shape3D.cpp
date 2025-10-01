#include "Shape3D.h"

Shape3D::Shape3D()
{
}

Shape3D::Shape3D(of3dPrimitive& parMesh)
{
	primitive = parMesh;
}

Shape3D::~Shape3D()
{

}

void Shape3D::setPrimitive(of3dPrimitive& parMesh)
{
	primitive = parMesh;
}

of3dPrimitive& Shape3D::getPrimitive()
{
	return primitive;
}

void Shape3D::setup()
{
}

void Shape3D::update()
{

}

void Shape3D::draw()
{
	primitive.draw();
}
