#pragma once

#include <list>
#include <GL/glut.h>

#include "../Drawing/Vertex.h"

class AuxDraw
{
	public:
	
		static void DrawText(
			int x, int y, int size, const char *string
		)
		{  
		  	glPushMatrix();
		    
				glRasterPos2f(x, y);
			
		        while(*string)
		        {
		        	glutBitmapCharacter(
		        		GLUT_BITMAP_TIMES_ROMAN_24, *string++
		        	);
		        }
		              
			glPopMatrix();
		}

		static void DrawPolygon(
			GLenum mode,
			std::vector<std::vector<float>> verticesCoordinates
		)
		{
			std::vector<Vertex> vertices =
				Vertex::GetVertices(verticesCoordinates);
			
			AuxDraw::DrawPolygon(mode, vertices);
		}
	
		static void DrawPolygon(
			GLenum mode, std::vector<Vertex> vertices
		)
		{
			glBegin(mode);
			
			for (Vertex vertex : vertices)
			{
				float x = vertex.GetCoordinate(0);
				float y = vertex.GetCoordinate(1);
				
				glVertex2f(x, y);	
			}
			
			glEnd();
		}
	
		static void DrawEllipse(int x, int y)
		{
			float d_x, d_y;
	
			float zoom_x=33;
			float zoom_y=50;

			float f_x = (float) x;
			float f_y = (float) y;
	
			d_x = f_x + 50.f;
			d_y = f_y + 120.f;

			glPushMatrix();
			
				glTranslatef(d_x, d_y, 0);
				glScalef(zoom_x, zoom_y, 1);
				glColor3f(0.8f, 0.8f ,0.8f);
			
				AuxDraw::_drawEllipseFill();
			
				AuxDraw::DrawEllipseContour();
			
			glPopMatrix();
		}
	
		static void _drawEllipseFill()
		{
			glBegin(GL_POLYGON);
				glVertex2f(-0.01600f,-2.85200f);
				glVertex2f(0.44762f,-2.83602f);
				glVertex2f(0.87370f,-2.79053f);
				glVertex2f(1.24993f,-2.71920f);
				glVertex2f(1.56399f,-2.62571f);
				glVertex2f(1.80356f,-2.51373f);
				glVertex2f(1.95634f,-2.38694f);
				glVertex2f(2.01000f,-2.24900f);
				glVertex2f(1.95634f,-2.11069f);
				glVertex2f(1.80356f,-1.98363f);
				glVertex2f(1.56399f,-1.87147f);
				glVertex2f(1.24993f,-1.77787f);
				glVertex2f(0.87370f,-1.70649f);
				glVertex2f(0.44762f,-1.66098f);
				glVertex2f(-0.01600f,-1.64500f);
				glVertex2f(-0.47962f,-1.66098f);
				glVertex2f(-0.90570f,-1.70649f);
				glVertex2f(-1.28193f,-1.77787f);
				glVertex2f(-1.59599f,-1.87147f);
				glVertex2f(-1.83556f,-1.98363f);
				glVertex2f(-1.98834f,-2.11069f);
				glVertex2f(-2.04200f,-2.24900f);
				glVertex2f(-1.98834f,-2.38694f);
				glVertex2f(-1.83556f,-2.51373f);
				glVertex2f(-1.59599f,-2.62571f);
				glVertex2f(-1.28193f,-2.71920f);
				glVertex2f(-0.90570f,-2.79053f);
				glVertex2f(-0.47962f,-2.83602f);
			glEnd();
		}
	
		static void DrawEllipseContour()
		{
			glColor3f(0,0,0);
			
			glBegin(GL_LINE_LOOP);
				glVertex2f(-0.01600,-2.85200);
				glVertex2f(0.44762,-2.83602);
				glVertex2f(0.87370,-2.79053);
				glVertex2f(1.24993,-2.71920);
				glVertex2f(1.56399,-2.62571);
				glVertex2f(1.80356,-2.51373);
				glVertex2f(1.95634,-2.38694);
				glVertex2f(2.01000,-2.24900);
				glVertex2f(1.95634,-2.11069);
				glVertex2f(1.80356,-1.98363);
				glVertex2f(1.56399,-1.87147);
				glVertex2f(1.24993,-1.77787);
				glVertex2f(0.87370,-1.70649);
				glVertex2f(0.44762,-1.66098);
				glVertex2f(-0.01600,-1.64500);
				glVertex2f(-0.47962,-1.66098);
				glVertex2f(-0.90570,-1.70649);
				glVertex2f(-1.28193,-1.77787);
				glVertex2f(-1.59599,-1.87147);
				glVertex2f(-1.83556,-1.98363);
				glVertex2f(-1.98834,-2.11069);
				glVertex2f(-2.04200,-2.24900);
				glVertex2f(-1.98834,-2.38694);
				glVertex2f(-1.83556,-2.51373);
				glVertex2f(-1.59599,-2.62571);
				glVertex2f(-1.28193,-2.71920);
				glVertex2f(-0.90570,-2.79053);
				glVertex2f(-0.47962,-2.83602);
			glEnd();
		}
};
