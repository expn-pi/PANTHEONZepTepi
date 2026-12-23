#pragma once

#include <vector>

#include <GL/glut.h>

#include "../Auxiliary/AuxDraw.h"

class Scenery
{
	public:

		static void Draw(void)
	    {
			float zoom = 55.0f;
        	float d_x = 320.0f;
        	float d_y = 195.0f;
			
			Scenery::_drawTop();

			glPushMatrix();
        	
				glTranslatef (d_x, d_y, 0.0f);
        	
				glScalef(zoom, zoom, 1.0f);
				
				Scenery::_drawButton();
        	
        	glPopMatrix();
		}
	
	private:
	
		static void _drawTop()
		{
			std::vector<std::vector<float>>
				topVertex = {
					{0.0f, 480.0f},
					{640.0f,480.0f},
					{640.0f, 440.0f},
					{0.0f, 440.0f}
				};
			
			glColor3f(0.67f, 0.67f, 0.67f);
			
			AuxDraw::DrawPolygon(GL_POLYGON, topVertex);
		}

		static void _drawButton()
		{
			Scenery::_drawUpperSemiCircle();
    				
			Scenery::_drawBase();

			Scenery::_drawExternalCircle();
			
			Scenery::_drawExternalCircleContour();
			 
			Scenery::_drawInternalCircle();

			Scenery::_drawInternalCircleCountour();

			Scenery::_drawPedestalCircle();
		}
	
		static void _drawUpperSemiCircle()
		{
			glColor3f(0.67,0.67,0.67);
			
			glBegin(GL_POLYGON);
				glVertex2f(5.83600,3.39900);
				glVertex2f(5.83600,4.58100);
				glVertex2f(-5.83800,4.58100);
				glVertex2f(-5.83800,3.44000);
				glVertex2f(-5.27851,3.25362);
				glVertex2f(-4.60370,3.08809);
				glVertex2f(-3.82630,2.94626);
				glVertex2f(-2.95908,2.83099);
				glVertex2f(-2.01479,2.74512);
				glVertex2f(-1.00618,2.69150);
				glVertex2f(0.05400,2.67300);
				glVertex2f(1.08222,2.69044);
				glVertex2f(2.06250,2.74101);
				glVertex2f(2.98317,2.82209);
				glVertex2f(3.83254,2.93105);
				glVertex2f(4.59893,3.06527);
				glVertex2f(5.27064,3.22213);
			glEnd();
		}
	
		static void _drawBase()
		{
			glColor3f(0.67,0.67,0.67);
			
			glBegin(GL_POLYGON);
				glVertex2f(5.83600,-2.39900);
				glVertex2f(5.83600,-3.58100);
				glVertex2f(-5.83800,-3.58100);
				glVertex2f(-5.83800,-2.44000);
				glVertex2f(-5.27851,-2.25362);
				glVertex2f(-4.60370,-2.08809);
				glVertex2f(-3.82630,-1.94626);
				glVertex2f(-2.95908,-1.83099);
				glVertex2f(-2.01479,-1.74512);
				glVertex2f(-1.00618,-1.69150);
				glVertex2f(0.05400,-1.67300);
				glVertex2f(1.08222,-1.69044);
				glVertex2f(2.06250,-1.74101);
				glVertex2f(2.98317,-1.82209);
				glVertex2f(3.83254,-1.93105);
				glVertex2f(4.59893,-2.06527);
				glVertex2f(5.27064,-2.22213);
			glEnd();
		}
	
		static void _drawExternalCircle()
		{
			glColor3f(0.84,0.84,0.84);
			
			glBegin(GL_POLYGON);
				glVertex2f(-0.01600,-3.19400);
				glVertex2f(1.00426,-3.10425);
				glVertex2f(1.94185,-2.84874);
				glVertex2f(2.76970,-2.44808);
				glVertex2f(3.46071,-1.92286);
				glVertex2f(3.98782,-1.29371);
				glVertex2f(4.32394,-0.58122);
				glVertex2f(4.44200,0.19400);
				glVertex2f(4.32394,0.96885);
				glVertex2f(3.98782,1.68107);
				glVertex2f(3.46071,2.31005);
				glVertex2f(2.76970,2.83515);
				glVertex2f(1.94185,3.23576);
				glVertex2f(1.00426,3.49125);
				glVertex2f(-0.01600,3.58100);
				glVertex2f(-1.03632,3.49125);
				glVertex2f(-1.97405,3.23576);
				glVertex2f(-2.80209,2.83515);
				glVertex2f(-3.49332,2.31005);
				glVertex2f(-4.02062,1.68107);
				glVertex2f(-4.35689,0.96885);
				glVertex2f(-4.47500,0.19400);
				glVertex2f(-4.35689,-0.58122);
				glVertex2f(-4.02062,-1.29371);
				glVertex2f(-3.49332,-1.9228);
				glVertex2f(-2.80209,-2.44808);
				glVertex2f(-1.97405,-2.84874);
				glVertex2f(-1.03632,-3.10425);
			glEnd();
		}
	
		static  void _drawExternalCircleContour()
		{
			glColor3f(0,0,0);
			
			glBegin(GL_LINE_LOOP);
				glVertex2f(-0.01600,-3.19400);
				glVertex2f(1.00426,-3.10425);
				glVertex2f(1.94185,-2.84874);
				glVertex2f(2.76970,-2.44808);
				glVertex2f(3.46071,-1.92286);
				glVertex2f(3.98782,-1.29371);
				glVertex2f(4.32394,-0.58122);
				glVertex2f(4.44200,0.19400);
				glVertex2f(4.32394,0.96885);
				glVertex2f(3.98782,1.68107);
				glVertex2f(3.46071,2.31005);
				glVertex2f(2.76970,2.83515);
				glVertex2f(1.94185,3.23576);
				glVertex2f(1.00426,3.49125);
				glVertex2f(-0.01600,3.58100);
				glVertex2f(-1.03632,3.49125);
				glVertex2f(-1.97405,3.23576);
				glVertex2f(-2.80209,2.83515);
				glVertex2f(-3.49332,2.31005);
				glVertex2f(-4.02062,1.68107);
				glVertex2f(-4.35689,0.96885);
				glVertex2f(-4.47500,0.19400);
				glVertex2f(-4.35689,-0.58122);
				glVertex2f(-4.02062,-1.29371);
				glVertex2f(-3.49332,-1.9228);
				glVertex2f(-2.80209,-2.44808);
				glVertex2f(-1.97405,-2.84874);
				glVertex2f(-1.03632,-3.10425);
			glEnd();
		}
	
		static void _drawInternalCircle()
		{
			glColor3f(0.5,0.5,0.5);
			
			glBegin(GL_POLYGON);
				glVertex2f(-0.01600,-2.91500);
				glVertex2f(0.92039,-2.83268);
				glVertex2f(1.78096,-2.59829);
				glVertex2f(2.54084,-2.23071);
				glVertex2f(3.17516,-1.74882);
				glVertex2f(3.65904,-1.17149);
				glVertex2f(3.96761,-0.51759);
				glVertex2f(4.07600,0.19400);
				glVertex2f(3.96762,0.90527);
				glVertex2f(3.65904,1.55905);
				glVertex2f(3.17516,2.13640);
				glVertex2f(2.54084,2.61840);
				glVertex2f(1.78096,2.98611);
				glVertex2f(0.92038,3.22062);
				glVertex2f(-0.01600,3.30300);
				glVertex2f(-0.95244,3.22062);
				glVertex2f(-1.81315,2.98611);
				glVertex2f(-2.57323,2.61840);
				glVertex2f(-3.20777,2.13640);
				glVertex2f(-3.69185,1.55905);
				glVertex2f(-4.00056,0.90527);
				glVertex2f(-4.10900,0.19400);
				glVertex2f(-4.00056,-0.51759);
				glVertex2f(-3.69185,-1.17149);
				glVertex2f(-3.20777,-1.74882);
				glVertex2f(-2.57323,-2.23071);
				glVertex2f(-1.81315,-2.59829);
				glVertex2f(-0.95244,-2.83268);
			glEnd();
		}
	
		static void _drawInternalCircleCountour()
		{
			glColor3f(0,0,0);
			
			glBegin(GL_LINE_LOOP);
				glVertex2f(-0.01600,-2.91500);
				glVertex2f(0.92039,-2.83268);
				glVertex2f(1.78096,-2.59829);
				glVertex2f(2.54084,-2.23071);
				glVertex2f(3.17516,-1.74882);
				glVertex2f(3.65904,-1.17149);
				glVertex2f(3.96761,-0.51759);
				glVertex2f(4.07600,0.19400);
				glVertex2f(3.96762,0.90527);
				glVertex2f(3.65904,1.55905);
				glVertex2f(3.17516,2.13640);
				glVertex2f(2.54084,2.61840);
				glVertex2f(1.78096,2.98611);
				glVertex2f(0.92038,3.22062);
				glVertex2f(-0.01600,3.30300);
				glVertex2f(-0.95244,3.22062);
				glVertex2f(-1.81315,2.98611);
				glVertex2f(-2.57323,2.61840);
				glVertex2f(-3.20777,2.13640);
				glVertex2f(-3.69185,1.55905);
				glVertex2f(-4.00056,0.90527);
				glVertex2f(-4.10900,0.19400);
				glVertex2f(-4.00056,-0.51759);
				glVertex2f(-3.69185,-1.17149);
				glVertex2f(-3.20777,-1.74882);
				glVertex2f(-2.57323,-2.23071);
				glVertex2f(-1.81315,-2.59829);
				glVertex2f(-0.95244,-2.83268);
			glEnd();
		}
	
		static void _drawPedestalCircle()
		{
			glColor3f(0.6f, 0.6f, 0.6f);
			
			glBegin(GL_POLYGON);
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
