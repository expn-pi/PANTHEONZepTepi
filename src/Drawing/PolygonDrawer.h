#pragma once

#include <list>
#include <cstdio>
#include <cstdlib>

#include <GL/glut.h>

#include "../Avatar/PolygonData.h"

// How Windows calls the functions that GLU receives. The
// other systems do not have it

#ifndef CALLBACK
#define CALLBACK
#endif

class PolygonDrawer
{
	private:

		using TessCallback = void (CALLBACK*)();

		// GLU keeps pointers to these vertices, and a list
		// never moves its elements in memory

		std::list<Vertex> _newVertices;

	public:

		void Draw(
			const PolygonData& polygon, bool isTessellated
		)
		{
			bool isClosed = polygon.isClosed;

			if (isClosed)
			{
				this->_drawFill(polygon, isTessellated);
			}

			bool isOutlined = polygon.isOutlined;

			if (isOutlined)
			{
				this->_drawOutline(polygon);
			}
		}

	private:

		void _drawFill(
			const PolygonData& polygon, bool isTessellated
		)
		{
			Color color = polygon.color;

			glColor3f(color.red, color.green, color.blue);

			if (isTessellated)
			{
				this->_tessellate(polygon);
			}
			else
			{
				this->_drawVertices(polygon, GL_POLYGON);
			}
		}

		void _drawOutline(const PolygonData& polygon)
		{
			glColor3f(0, 0, 0);

			bool isClosed = polygon.isClosed;

			if (isClosed)
			{
				this->_drawVertices(polygon, GL_LINE_LOOP);
			}
			else
			{
				this->_drawVertices(polygon, GL_LINE_STRIP);
			}
		}

		void _drawVertices(
			const PolygonData& polygon, GLenum mode
		)
		{
			glBegin(mode);

			for (Vertex& vertex : polygon.vertices)
			{
				double* coordinates = vertex.data();

				glVertex2dv(coordinates);
			}

			glEnd();
		}

		// Tessellation

		// OpenGL only fills convex polygons correctly, so GLU
		// cuts the polygon into triangles and draws them

		void _tessellate(const PolygonData& polygon)
		{
			this->_newVertices.clear();

			GLUtesselator* tessellator =
				this->_createTessellator();

			gluTessBeginPolygon(
				tessellator, this
			);

			gluTessBeginContour(tessellator);

			for (Vertex& vertex : polygon.vertices)
			{
				double* coordinates = vertex.data();

				gluTessVertex(
					tessellator, coordinates,
					coordinates
				);
			}

			gluTessEndContour(tessellator);

			gluTessEndPolygon(tessellator);

			gluDeleteTess(tessellator);
		}

		GLUtesselator* _createTessellator()
		{
			GLUtesselator* tessellator = gluNewTess();

			gluTessCallback(
				tessellator, GLU_TESS_BEGIN,
				(TessCallback) glBegin
			);

			gluTessCallback(
				tessellator, GLU_TESS_VERTEX,
				(TessCallback) glVertex3dv
			);

			gluTessCallback(
				tessellator, GLU_TESS_END,
				(TessCallback) glEnd
			);

			gluTessCallback(
				tessellator, GLU_TESS_COMBINE_DATA,
				(TessCallback) PolygonDrawer::_addNewVertex
			);

			gluTessCallback(
				tessellator, GLU_TESS_ERROR,
				(TessCallback) PolygonDrawer::_stopOnError
			);

			return tessellator;
		}

		// GLU calls it when two edges cross, because the
		// crossing point needs a vertex of its own

		static void CALLBACK _addNewVertex(
			GLdouble coordinates[3], void* neighbors[4],
			GLfloat weights[4], void** newVertex,
			void* owner
		)
		{
			PolygonDrawer* drawer = (PolygonDrawer*) owner;

			double x = coordinates[0];

			double y = coordinates[1];

			double z = coordinates[2];

			Vertex vertex = { x, y, z };

			drawer->_newVertices.push_back(vertex);

			Vertex& storedVertex = drawer->_newVertices.back();

			*newVertex = storedVertex.data();
		}

		static void CALLBACK _stopOnError(GLenum errorCode)
		{
			const GLubyte* message =
				gluErrorString(errorCode);

			std::fprintf(
				stderr, "PolygonDrawer: %s\n",
				message
			);

			std::exit(EXIT_FAILURE);
		}
};
