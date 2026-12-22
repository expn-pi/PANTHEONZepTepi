#include <stdlib.h>
#include <gl/glut.h>
#include <stdio.h>
#include <string.h>	
		

#ifndef CALLBACK 
#define CALLBACK
#endif

//---------------Estruturas e Variaveis-------------------------//
int Lista;


struct Cor{
	float R;
	float G;
	float B;
};


struct Lim{ //Registra o inicio e o fim do desenho na pilha
	int Inf;
	int Sup;
};

struct Arm1V{ //Armazenamento para desenhos com 1 variavel
	struct Lim Tam[3];
};

struct Arm2V{ //Armazenamento para desenhos com 2 variaveis
	struct Arm1V Tam[3];
	struct Lim Aux; //Matriz Auxiliar
};

struct Arm3V{ //Armazenamento para desenhos com 3 variaveis
	struct Arm2V Tam[3];
	struct Lim Aux; //Matriz Auxiliar
};



struct Des2V{ //Tipo para desenhos com 2 variaveis
	struct Cor	C; //Cor
	int Fechado,SContorno;
	float V1,V2;								//Variacao da 1 e 2 variavel
	struct Arm2V D;									//Desenhos,(9)
};

struct Des3V{									//Tipo para desenhos com 3 variaveis
	struct Cor C;										//Cor
	int Fechado,SContorno;
	float V1,V2,V3;								//Variacao da 1, 2 e 3 variaves
	struct Arm3V D;									//Desenhos,(27)
};

struct Caracteristica{							//Valor da caracteristica (na barra e absoluto)
	int Desloc;
	float Valor;
};

struct Mulher{									//O Corpo e seus Componentes
	struct Des3V Peitos[6];
	struct Des2V Bacia[2];
	struct Des2V Tronco[5];
	struct Des2V Pes[8];
	struct Des2V Pernas[10];
	struct Des2V Bracos[4];
	struct Des2V Cabeca[5];
	struct Des2V Boca[9];
	struct Des2V Olhos[14];
	struct Des3V Nariz[6];
}Mulher;

struct RoupaFem{
	struct Des2V Blusa[3];
	struct Des2V Calca[4];
}RoupaFem;

struct CabeloFem{
	struct Des2V Cabelof[5];
	struct Des2V Cabelot[3];
	struct Des2V Sobrancelhas[2];
}CabeloFem;

struct Homem{									//O Corpo e seus Componentes
	struct Des2V Peitoral[6];
	struct Des2V Bacia[2];
	struct Des2V Tronco[5];
	struct Des2V Pes[8];
	struct Des2V Pernas[10];
	struct Des2V Bracos[4];
	struct Des2V Cabeca[5];
	struct Des2V Boca[3];
	struct Des2V Olhos[12];
	struct Des3V Nariz[6];
}Homem;

struct RoupaMasc{
	struct Des2V Blusa[3];
	struct Des2V Calca[4];
}RoupaMasc;

struct CabeloMasc{
	struct Des2V Cabelof[5];
	struct Des2V Cabelot[3];
	struct Des2V Sobrancelhas[2];
}CabeloMasc;

struct Zoom{									//Zoom	
	float Corpo;
	float Face;
}Zoom;

struct mouse{//informacoes sobre o mouse
	int x;
	int	y;
	int	x_ant;
	int	y_ant;
	int b;
}mouse;

struct Morfo{				//Caracteristicas Morfologicas do corpo
	char Nome[50];
	int Sexo;
	int Careca;
    int Pelado;
	struct Caracteristica TamPeitos;								
	struct Caracteristica Musculos;								
	struct Caracteristica MuscPernas;
	struct Caracteristica MuscTronco;
	struct Caracteristica Gordura;
	struct Caracteristica GordPernas;
	struct Caracteristica GordTronco;
	struct Caracteristica GordFace;
	struct Caracteristica Altura;
	struct Caracteristica Queixo;
	struct Caracteristica TamBoca;
	struct Caracteristica LarBoca;
	struct Caracteristica TamOlhos;
	struct Caracteristica IncOlhos;
	struct Caracteristica TamNariz;
	struct Caracteristica LarNariz;
	struct Caracteristica IncNariz;
	struct Caracteristica TamCabelo;
	struct Caracteristica OndCabelo;
}Morfo;

struct Cores{										//Cores das partes do corpo
	struct Cor Pele;
	struct Cor Batom;
	struct Cor Cabelo;
	struct Cor Iris;
}Cores;

struct Palheta{										//Indica uma cor a a sua quantidade
	struct Cor Cor2;
	int Quant;
};

struct P{											//Variaveis para a tela de cores
	struct Palheta Pele[4];
	struct Palheta Iris[4];
	struct Palheta Cabelo[4];
}P;

struct Janela{										//Variaveis da Janela										
	int Max_x;
	int Max_y;
	int x;
	int y;	
}Janela;



char Grupo[10];									//Grupo a ser trabalhado, (Mudanca de Tela)
char Funcao[10];								//Funcao a ser execultada, (cliques de botao)

double M[100000][3];									//Deposito para desenhos

unsigned long int topo=0;							//topo do deposito


//----------------------Funcoes----------------------------------//


void CALLBACK beginCallback(GLenum which){
   glBegin(which);
}

void CALLBACK errorCallback(GLenum errorCode){
   const GLubyte *estring;

   estring = gluErrorString(errorCode);
   fprintf(stderr, "Tessellation Error: %s\n", estring);
   exit(0);
}

void CALLBACK endCallback(void){
   glEnd();
}

GLdouble *vertex;
//Vertices created by the tessellation
GLdouble _newVertices[1000][3];
//Count how many vertices are used to current polygon
int _newVerticesCount=0;		

void CALLBACK combineCallback(
	GLdouble coords[3], GLdouble *vertex_data[4],
	GLfloat weight[4], GLdouble **dataOut
){
	vertex = _newVertices[_newVerticesCount];
	_newVerticesCount++;

	vertex[0] = coords[0];
	vertex[1] = coords[1];
	vertex[2] = coords[2];

	*dataOut = vertex;
}

//The type that gluTessCallback expects for every callback
typedef void (CALLBACK *TessCallback)();

//Separa os Poligonos Concavos em Poligonos Convexos
void Destrincha (int inicio,int fim){
	
	_newVerticesCount=0;
	
	GLUtesselator *tobj;

	tobj = gluNewTess();
	gluTessCallback(
		tobj, GLU_TESS_VERTEX, (TessCallback) glVertex3dv
	);
	gluTessCallback(
		tobj, GLU_TESS_BEGIN, (TessCallback) beginCallback
	);
	gluTessCallback(tobj, GLU_TESS_END, endCallback);
	gluTessCallback(
		tobj, GLU_TESS_ERROR, (TessCallback) errorCallback
	);
	gluTessCallback(
		tobj, GLU_TESS_COMBINE, (TessCallback) combineCallback
	);

	glShadeModel(GL_FLAT);
	gluTessBeginPolygon(tobj, NULL);
		gluTessBeginContour(tobj);
		for(int i=inicio;i<=fim;i++){
			gluTessVertex(tobj, M[i], M[i]);
		}
		gluTessEndContour(tobj);
	gluTessEndPolygon(tobj);

	gluDeleteTess(tobj);
}

void reshape (int w, int h){
   glViewport(0, 0, (GLsizei) w, (GLsizei) h);
   glMatrixMode(GL_PROJECTION);
   glLoadIdentity();
   gluOrtho2D(0.0, (GLdouble) w, 0.0, (GLdouble) h);
}

void DesenhaTexto(int x,int y,int tamanho,const char *string)			//Desenha um texto de certo tamanho em uma posicao especifica
{  
  	glPushMatrix();
        glRasterPos2f(x,y); 
        while(*string)
             glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24,*string++); 
	glPopMatrix();
}


void DesPolig2V(int Qual, struct Des2V Pol){
	int i,I,S;
	I=Pol.D.Aux.Inf;
	S=Pol.D.Aux.Sup;

	if(!Pol.Fechado){
		glColor3f(0,0,0);
		glBegin(GL_LINE_STRIP);//Desenha o Contorno
			for(i=I;i<=S;i++)
				glVertex2f(M[i][0],M[i][1]);
		glEnd();
	}
	else{
		//Desenha o Poligono
		glColor3f(Pol.C.R,Pol.C.G,Pol.C.B);						
		
		if(Qual)
		{
			//Qualidade Superior
			Destrincha(I,S);			
		}
		else{
			//Qualidade Inferior
			glBegin(GL_POLYGON);
				for(i=I;i<=S;i++)
					glVertex2f(M[i][0],M[i][1]); 
			glEnd();
		}
		//Desenha o contorno do poligono
		if(!Pol.SContorno){
			glColor3f(0,0,0);
			//Desenha o Contorno
			glBegin(GL_LINE_LOOP);
				for(i=I;i<=S;i++)
					glVertex2f(M[i][0],M[i][1]);
			glEnd();
		}
	}
}

void DesPolig3V(int Qual, struct Des3V Pol)
{
	int i,I,S;
	I=Pol.D.Aux.Inf;
	S=Pol.D.Aux.Sup;

	if(!Pol.Fechado)
	{
		glColor3f(0,0,0);
		glBegin(GL_LINE_STRIP);//Desenha o Contorno
			for(i=I;i<=S;i++)
				glVertex2f((M[i][0]),(M[i][1]));
		glEnd();
	}
	else
	{
		glColor3f(Pol.C.R,Pol.C.G,Pol.C.B);
			glColor3f(Pol.C.R,Pol.C.G,Pol.C.B);
			glBegin(GL_POLYGON);//Desenha o Poligono
				for(i=I;i<=S;i++)
					glVertex2f((M[i][0]),(M[i][1]));
			glEnd();

		if(!Pol.SContorno){//Desenha o contorno do poligono
			glColor3f(0,0,0);
			glBegin(GL_LINE_LOOP);//Desenha o Contorno
				for(i=I;i<=S;i++)
					glVertex2f((M[i][0]),(M[i][1]));
			glEnd();
		}
	}
}

void Orelha(int x,int y,const char *nome,char *atual){
	int dx=100,dy=20;//tamanho da barra
	int x1,x2,y1,y2;//coordenadas auxilares da Orelha

	x1=x;
	y1=y;
	x2=x+dx;
	y2=y+dy;
	
	if(!strcmp(nome,atual)) glColor3f(0 ,0, 0);
	else{
		glColor3f(0.55 ,0.55, 0.55);
		if((mouse.x>x1)&&(mouse.x<x2)&&(mouse.y>y1)&&(mouse.y<y2)&&(mouse.b))
			strcpy(atual,nome);
	}
	DesenhaTexto(x+5,y+5,20,nome);
}

void Elipse(int x, int y)
{
	float Dx, Dy;
	
	float ZOOMx=33;
	float ZOOMy=50;

	float f_x = (float) x;
	float f_y = (float) y;
	
	Dx=f_x+50.f;
	Dy=f_y+120.f;

	glPushMatrix();
	glTranslatef(Dx,Dy,0);
	glScalef(ZOOMx,ZOOMy,1);
	glColor3f(0.8f,0.8f,0.8f);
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
	glPopMatrix();
}

void Cenario(void){//Desenha o Cenario
	int ZOOM=55,Dx=320,Dy=195;
	
	glColor3f(0.67,0.67,0.67);//Topo
	glBegin(GL_POLYGON);
		glVertex2f(0,480);
		glVertex2f(640,480);
		glVertex2f(640,440);
		glVertex2f(0,440);
	glEnd();

	glPushMatrix();
	glTranslatef (Dx, Dy, 0.0);
	glScalef(ZOOM,ZOOM,1);
	glColor3f(0.67,0.67,0.67);//Semi-Circunferencia Superior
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


	glColor3f(0.67,0.67,0.67);//Base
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
    	
	glColor3f(0.84,0.84,0.84);//Circulo Externo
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

	glColor3f(0,0,0);//Contorno do Circulo externo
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
 
	glColor3f(0.5,0.5,0.5);//Circulo Interno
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

	glColor3f(0,0,0);//Contorno Circulo Interno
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

	glColor3f(0.6,0.6,0.6);
	glBegin(GL_POLYGON);//Circulo Pedestal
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
	glPopMatrix();
}

void CopiaCor(struct Cor *C1,struct Cor C2){
	(*C1).R=C2.R;
	(*C1).G=C2.G;
	(*C1).B=C2.B;
}

void AtivaCor(struct Cor C){
	glColor3f(C.R,C.G,C.B);
}

void BalanciaCor(struct Cor *C1,struct Palheta P[]){
	int i=0;
	float total=0;
	
	(*C1).R=0;
	(*C1).G=0;
	(*C1).B=0;

	for(i=0;i<4;i++){
		(*C1).R += (P[i].Cor2.R) * (P[i].Quant);
		(*C1).G += (P[i].Cor2.G) * (P[i].Quant);
		(*C1).B += (P[i].Cor2.B) * (P[i].Quant);	
		total += P[i].Quant;
	}
	(*C1).R = (float) (*C1).R/total;
	(*C1).G = (float) (*C1).G/total;
	(*C1).B = (float) (*C1).B/total;
}

void TabCor(int x, int y,const char *nome, struct Cor *CorDestino, struct Palheta P[]){
	int i;

	glColor3f(0.8,0.8,0.8);//Barra Trazeira
	glBegin(GL_POLYGON);
		glVertex2f(x+30,y);
		glVertex2f(x,y+30);
		glVertex2f(x,y+145);
		glVertex2f(x+160,y+145);
		glVertex2f(x+190,y+115);
		glVertex2f(x+190,y);               
	glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x+30,y);
		glVertex2f(x,y+30);
		glVertex2f(x,y+145);
		glVertex2f(x+160,y+145);
		glVertex2f(x+190,y+115);
		glVertex2f(x+190,y);               
	glEnd();

	DesenhaTexto(x+10,y+120,0,nome);//Cor tratada

	AtivaCor(*CorDestino);//Cor Atual
	glBegin(GL_POLYGON);
		glVertex2f(x+20,y);
		glVertex2f(x+20,y+20);
		glVertex2f(x+200,y+20);
		glVertex2f(x+200,y);               
	glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x+20,y);
		glVertex2f(x+20,y+20);
		glVertex2f(x+200,y+20);
		glVertex2f(x+200,y);               
	glEnd();

	for(i=0;i<4;i++){//Cores Disponiveis

		AtivaCor(P[i].Cor2);
		glBegin(GL_POLYGON);
		        glVertex2f(x+10+(45*i),y+30+60);
		        glVertex2f(x+10+(45*i),y+50+60);
		        glVertex2f(x+45+(45*i),y+50+60);
		        glVertex2f(x+45+(45*i),y+30+60);               
		glEnd();
		glColor3f(0,0,0);
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+10+(45*i),y+30+60);
		        glVertex2f(x+10+(45*i),y+50+60);
		        glVertex2f(x+45+(45*i),y+50+60);
		        glVertex2f(x+45+(45*i),y+30+60);               
		glEnd();
		
		glColor3f(1,1,1);//Simbolo de Igual (Seta Cor)
		glBegin(GL_POLYGON);
		        glVertex2f(x+18+(45*i),y+34+60);
		        glVertex2f(x+18+(45*i),y+38+60);
		        glVertex2f(x+37+(45*i),y+38+60);
		        glVertex2f(x+37+(45*i),y+34+60);               
		glEnd();
			glBegin(GL_POLYGON);
		        glVertex2f(x+18+(45*i),y+42+60);
		        glVertex2f(x+18+(45*i),y+46+60);
		        glVertex2f(x+37+(45*i),y+46+60);
		        glVertex2f(x+37+(45*i),y+42+60);               
		glEnd();

		glColor3f(0,0,0);//Contorno
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+18+(45*i),y+34+60);
		        glVertex2f(x+18+(45*i),y+38+60);
		        glVertex2f(x+37+(45*i),y+38+60);
		        glVertex2f(x+37+(45*i),y+34+60);               
		glEnd();
			glBegin(GL_LINE_LOOP);
		        glVertex2f(x+18+(45*i),y+42+60);
		        glVertex2f(x+18+(45*i),y+46+60);
		        glVertex2f(x+37+(45*i),y+46+60);
		        glVertex2f(x+37+(45*i),y+42+60);               
		glEnd();

		if((mouse.x>x+10+(45*i))&&(mouse.x<(x+45+(45*i)))&&(mouse.y>(y+30+60))&&(mouse.y<y+50+60)&&(mouse.b)){
			P[i].Quant=1;
			if(i!=0) P[0].Quant=0;
			if(i!=1) P[1].Quant=0;
			if(i!=2) P[2].Quant=0;
			if(i!=3) P[3].Quant=0;
		}

		AtivaCor(P[i].Cor2);
		glBegin(GL_POLYGON);
		        glVertex2f(x+10+(45*i),y+60);
		        glVertex2f(x+10+(45*i),y+80);
		        glVertex2f(x+45+(45*i),y+80);
		        glVertex2f(x+45+(45*i),y+60);               
		glEnd();
		glColor3f(0,0,0);
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+10+(45*i),y+60);
		        glVertex2f(x+10+(45*i),y+80);
		        glVertex2f(x+45+(45*i),y+80);
		        glVertex2f(x+45+(45*i),y+60);               
		glEnd();

		glColor3f(1,1,1);//Simbolo de Mais (Acrescenta Cor)
		glBegin(GL_POLYGON);
		        glVertex2f(x+18+(45*i),y+68);
		        glVertex2f(x+18+(45*i),y+72);
		        glVertex2f(x+37+(45*i),y+72);
		        glVertex2f(x+37+(45*i),y+68);               
		glEnd();
		glBegin(GL_POLYGON);
		        glVertex2f(x+25+(45*i),y+63);
		        glVertex2f(x+25+(45*i),y+77);
		        glVertex2f(x+30+(45*i),y+77);
		        glVertex2f(x+30+(45*i),y+63);               
		glEnd();
		glColor3f(0,0,0);//Contorno
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+18+(45*i),y+68);
		        glVertex2f(x+18+(45*i),y+72);
				glVertex2f(x+25+(45*i),y+72);
				glVertex2f(x+25+(45*i),y+77);
				glVertex2f(x+30+(45*i),y+77);
				glVertex2f(x+30+(45*i),y+72);
		        glVertex2f(x+37+(45*i),y+72);
		        glVertex2f(x+37+(45*i),y+68);
				glVertex2f(x+30+(45*i),y+68);
				glVertex2f(x+30+(45*i),y+63);
				glVertex2f(x+25+(45*i),y+63);
				glVertex2f(x+25+(45*i),y+68);
		glEnd();
	
		

		if((mouse.x>x+10+(45*i))&&(mouse.x<(x+45+(45*i)))&&(mouse.y>(y+60))&&(mouse.y<y+80)&&(mouse.b)){
			P[i].Quant+=1;
		}

		AtivaCor(P[i].Cor2);
		glBegin(GL_POLYGON);
		        glVertex2f(x+10+(45*i),y+90-60);
		        glVertex2f(x+10+(45*i),y+110-60);
		        glVertex2f(x+45+(45*i),y+110-60);
		        glVertex2f(x+45+(45*i),y+90-60);               
		glEnd();
		glColor3f(0,0,0);
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+10+(45*i),y+90-60);
		        glVertex2f(x+10+(45*i),y+110-60);
		        glVertex2f(x+45+(45*i),y+110-60);
		        glVertex2f(x+45+(45*i),y+90-60);               
		glEnd();

		glColor3f(1,1,1);//Simbolo de Menos (Retira Cor)
		glBegin(GL_POLYGON);
		        glVertex2f(x+18+(45*i),y+98-60);
		        glVertex2f(x+18+(45*i),y+102-60);
		        glVertex2f(x+37+(45*i),y+102-60);
		        glVertex2f(x+37+(45*i),y+98-60);               
		glEnd();

		glColor3f(0,0,0);//Contorno
		glBegin(GL_LINE_LOOP);
		        glVertex2f(x+18+(45*i),y+98-60);
		        glVertex2f(x+18+(45*i),y+102-60);
		        glVertex2f(x+37+(45*i),y+102-60);
		        glVertex2f(x+37+(45*i),y+98-60);               
		glEnd();

		if((mouse.x>x+10+(45*i))&&(mouse.x<(x+45+(45*i)))&&(mouse.y>(y+90-60))&&(mouse.y<y+110-60)&&(mouse.b)){
			P[i].Quant-=1;
			if(P[i].Quant<0) P[i].Quant=0;
		}
		BalanciaCor(CorDestino,P);
	}
}

void Botao(int x,int y,const char *s, char *f){
	int dx=100,dy=-7;//tamanho da barra

	glColor3f(0.8,0.8,0.8);//Barra Trazeira

	Elipse(x,y+20);

	glColor3f(0,0,0);
	
	DesenhaTexto(x+10,y+20,20,s);

	if((mouse.x>x)&&(mouse.x<x+100)&&(mouse.y>y)&&(mouse.y<y+50)&&(mouse.b)){
		strcpy(f,s);
	}
}

void Salvar(char *Nome, char *s){ //Salva as configuracoes do usuario
	
	FILE *arq;									
	const char *Extencao=".xml";
	const char *Prefixo="Arquivos/";
	char Limpo[50]="";
	strcat(Limpo,Prefixo);
	strcat(Limpo,Nome);
	strcat(Limpo,Extencao);
	
	if((arq=fopen(Limpo,"wt"))==NULL){
	}else{
		fputs("<?xml  version=\"1.0\" encoding=\"UTF-8\"?>",arq);

		fputs("\n<cv sexo=\"",arq);
		if(!Morfo.Sexo) fputs("f",arq);
		else		   fputs("m",arq);
		fputs("\">",arq);
		
		if(Morfo.Altura.Valor){
			fputs("\n<altura>",arq);
			sprintf(Limpo,"%f",Morfo.Altura.Valor);
			fputs(Limpo,arq);
			fputs("</altura>",arq);
		}
		
		if((Morfo.TamPeitos.Valor)&&(!Morfo.Sexo)){
			fputs("\n<seios>",arq);
			sprintf(Limpo,"%f",Morfo.TamPeitos.Valor);
			fputs(Limpo,arq);
			fputs("</seios>",arq);
		}

		if((Morfo.Musculos.Valor)||(Morfo.MuscTronco.Valor)||(Morfo.MuscPernas.Valor)){
			fputs("\n<musculos>",arq);

			if(Morfo.Musculos.Valor){
				sprintf(Limpo,"%f",Morfo.Musculos.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.MuscTronco.Valor){
				fputs("\n<tronco>",arq);
				sprintf(Limpo,"%f",Morfo.MuscTronco.Valor);
				fputs(Limpo,arq);
				fputs("</tronco>",arq);
			}

			if(Morfo.MuscPernas.Valor){
				fputs("\n<pernas>",arq);
				sprintf(Limpo,"%f",Morfo.MuscPernas.Valor);
				fputs(Limpo,arq);
				fputs("</pernas>",arq);
			}

			fputs("</musculos>",arq);
		}

		if((Morfo.Gordura.Valor)||(Morfo.GordTronco.Valor)||(Morfo.GordPernas.Valor)||(Morfo.GordFace.Valor)){
			fputs("\n<gordura>",arq);
			
			if(Morfo.Musculos.Valor){
				sprintf(Limpo,"%f",Morfo.Gordura.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.GordTronco.Valor){
				fputs("\n<tronco>",arq);
				sprintf(Limpo,"%f",Morfo.GordTronco.Valor);
				fputs(Limpo,arq);
				fputs("</tronco>",arq);
			}

			if(Morfo.GordPernas.Valor){
				fputs("\n<pernas>",arq);
				sprintf(Limpo,"%f",Morfo.GordPernas.Valor);
				fputs(Limpo,arq);
				fputs("</pernas>",arq);
			}

			if(Morfo.GordFace.Valor){
				fputs("\n<face>",arq);
				sprintf(Limpo,"%f",Morfo.GordFace.Valor);
				fputs(Limpo,arq);
				fputs("</face>",arq);
			}

			fputs("</gordura>",arq);
		}
		
		if(Morfo.Queixo.Valor){
			fputs("\n<queixo>",arq);
			sprintf(Limpo,"%f",Morfo.Queixo.Valor);
			fputs(Limpo,arq);
			fputs("</queixo>",arq);
		}

		if((P.Pele[0].Quant!=1)||(P.Pele[1].Quant!=1)||(P.Pele[2].Quant!=1)||(P.Pele[3].Quant!=1)){
			
			fputs("\n<pele>",arq);
			
			/*fputs("<cor R=\"",arq);
			sprintf(Limpo,"%f",Cores.Pele.R);
			fputs(Limpo,arq);
			fputs("\" G=\"",arq);
			sprintf(Limpo,"%f",Cores.Pele.G);
			fputs(Limpo,arq);
			fputs("\" B=\"",arq);
			sprintf(Limpo,"%f",Cores.Pele.B);
			fputs(Limpo,arq);
			fputs("\">\n",arq);*/

			if(P.Pele[0].Quant){
				fputs("\n<branca>",arq);
				sprintf(Limpo,"%f",(float)P.Pele[0].Quant);
				fputs(Limpo,arq);
				fputs("</branca>",arq);
			}

			if(P.Pele[1].Quant){
				fputs("\n<indigena>",arq);
				sprintf(Limpo,"%f",(float)P.Pele[1].Quant);
				fputs(Limpo,arq);
				fputs("</indigena>",arq);
			}

			if(P.Pele[2].Quant){
				fputs("\n<negra>",arq);
				sprintf(Limpo,"%f",(float)P.Pele[2].Quant);
				fputs(Limpo,arq);
				fputs("</negra>",arq);
			}

			if(P.Pele[3].Quant){
				fputs("\n<oriental>",arq);
				sprintf(Limpo,"%f",(float)P.Pele[3].Quant);
				fputs(Limpo,arq);
				fputs("</oriental>",arq);
			}

			fputs("</pele>",arq);
		}

		if((Morfo.TamBoca.Valor)||(Morfo.LarBoca.Valor)){
			fputs("\n<boca>",arq);

			if(Morfo.TamBoca.Valor){
				sprintf(Limpo,"%f",(float)Morfo.TamBoca.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.LarBoca.Valor){
				fputs("\n<largura>",arq);
				sprintf(Limpo,"%f",(float)Morfo.LarBoca.Valor);
				fputs(Limpo,arq);
				fputs("</largura>",arq);
			}

			fputs("</boca>",arq);
		}

		if((Morfo.TamNariz.Valor)||(Morfo.LarNariz.Valor)||(Morfo.IncNariz.Valor)){
			fputs("\n<nariz>",arq);

			if(Morfo.TamNariz.Valor){
				sprintf(Limpo,"%f",(float)Morfo.TamNariz.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.LarNariz.Valor){
				fputs("\n<largura>",arq);
				sprintf(Limpo,"%f",(float)Morfo.LarNariz.Valor);
				fputs(Limpo,arq);
				fputs("</largura>",arq);
			}

			if(Morfo.IncNariz.Valor){
				fputs("\n<inclinacao>",arq);
				sprintf(Limpo,"%f",(float)Morfo.IncNariz.Valor);
				fputs(Limpo,arq);
				fputs("</inclinacao>",arq);
			}

			fputs("</nariz>",arq);
		}
		
		if(Morfo.TamOlhos.Valor||Morfo.IncOlhos.Valor||(P.Iris[0].Quant!=1)||(P.Iris[1].Quant!=1)||(P.Iris[2].Quant!=1)||(P.Iris[3].Quant!=1)){
			
			fputs("\n<olhos>",arq);
			
			if(Morfo.TamOlhos.Valor){
				sprintf(Limpo,"%f",(float)Morfo.TamOlhos.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.IncOlhos.Valor){
				fputs("\n<inclinacao>",arq);
				sprintf(Limpo,"%f",(float)Morfo.IncOlhos.Valor);
				fputs(Limpo,arq);
				fputs("</inclinacao>",arq);
			}
			
			if((P.Iris[0].Quant!=1)||(P.Iris[1].Quant!=1)||(P.Iris[2].Quant!=1)||(P.Iris[3].Quant!=1)){
				if(P.Iris[0].Quant){
					fputs("\n<negros>",arq);
					sprintf(Limpo,"%f",(float)P.Iris[0].Quant);
					fputs(Limpo,arq);
					fputs("</negros>",arq);
				}
				
				if(P.Iris[1].Quant){
					fputs("\n<verdes>",arq);
					sprintf(Limpo,"%f",(float)P.Iris[1].Quant);
					fputs(Limpo,arq);
					fputs("</verdes>",arq);
				}

				if(P.Iris[2].Quant){
					fputs("\n<azuis>",arq);
					sprintf(Limpo,"%f",(float)P.Iris[2].Quant);
					fputs(Limpo,arq);
					fputs("</azuis>",arq);
				}

				if(P.Iris[3].Quant){
					fputs("\n<castanhos>",arq);
					sprintf(Limpo,"%f",(float)P.Iris[3].Quant);
					fputs(Limpo,arq);
					fputs("</castanhos>",arq);
				}
			}
			fputs("</olhos>",arq);
		}
		
		if((Morfo.TamCabelo.Valor)||(Morfo.OndCabelo.Valor)||(P.Cabelo[0].Quant!=1)||(P.Cabelo[1].Quant!=1)||(P.Cabelo[2].Quant!=1)||(P.Cabelo[3].Quant!=1)){
			
			fputs("\n<cabelos>",arq);

			if(Morfo.TamCabelo.Valor){
				sprintf(Limpo,"%f",(float)Morfo.TamCabelo.Valor);
				fputs(Limpo,arq);
			}

			if(Morfo.OndCabelo.Valor){
				fputs("\n<ondulacao>",arq);
				sprintf(Limpo,"%f",(float)Morfo.OndCabelo.Valor);
				fputs(Limpo,arq);
				fputs("</ondulacao>",arq);
			}

			if((P.Cabelo[0].Quant!=1)||(P.Cabelo[1].Quant!=1)||(P.Cabelo[2].Quant!=1)||(P.Cabelo[3].Quant!=1)){
				if(P.Cabelo[0].Quant){
					fputs("\n<negros>",arq);
					sprintf(Limpo,"%f",(float)P.Cabelo[0].Quant);
					fputs(Limpo,arq);
					fputs("</negros>",arq);
				}
				
				if(P.Cabelo[1].Quant){
					fputs("\n<castanhos>",arq);
					sprintf(Limpo,"%f",(float)P.Cabelo[1].Quant);
					fputs(Limpo,arq);
					fputs("</castanhos>",arq);
				}

				if(P.Cabelo[2].Quant){
					fputs("\n<loiros>",arq);
					sprintf(Limpo,"%f",(float)P.Cabelo[2].Quant);
					fputs(Limpo,arq);
					fputs("</loiros>",arq);
				}

				if(P.Cabelo[3].Quant){
					fputs("\n<ruivos>",arq);
					sprintf(Limpo,"%f",(float)P.Cabelo[3].Quant);
					fputs(Limpo,arq);
					fputs("</ruivos>",arq);
				}
			}
			fputs("</cabelos>",arq);
		}

		fputs("\n</cv>",arq);
		fclose(arq);
		strcpy(s,"");
	}
};

char *r_strstr(char *s1,const char *s2){
	int i, j, k, esquerda =0;

	for(i=0;s1[i];i++)
		for(j=i, k=0; s1[j]==s2[k];j++,k++)
			if(! s2[k+1])
				esquerda = i;
	return((esquerda) ? s1+esquerda: NULL);
}

char *str_pedaco(char *s,char *aux, int inicio, int fim){
	int i;
	for(i=inicio;i<fim;i++)
		aux[i-inicio]=s[i];
	aux[fim-inicio]='\0';
	return aux;
}

char *Atributo(char *s1,const char *s2,char *aux){
	
	char *tag = strstr(s1,s2);
	int isTagMissing = tag == NULL;

	if(isTagMissing)
	{
		aux[0]='\0';
		return aux;
	}
	else
	{
		int indice1 = tag - s1 + strlen(s2)+1;
		int indice2 = r_strstr(s1,s2)-s1-2;
		return str_pedaco(s1,aux,indice1, indice2);
	}
}

void Arq_Ler(FILE *arq,char *s){
	int i=0;
	fseek(arq, 0, SEEK_SET);
	while((s[i++]=fgetc(arq))!=EOF);
	s[i]='\0';
}

void Ajusta2V(struct Des2V Pol){
 	long int u1,u2,i,j,quant,pp,pg,gp,gg,a;
	float Va1,Va2;
	a =Pol.D.Aux.Inf;
	quant = (Pol.D.Aux.Sup) - a;
	
	if(Pol.V1<0) {	u1=0; Va1=1+Pol.V1;
	}else{			u1=1; Va1=Pol.V1;
	}
	if(Pol.V2<0) {	u2=0; Va2=1+Pol.V2;
	}else{			u2=1; Va2=Pol.V2;
	}

	pp=Pol.D.Tam[u1].Tam[u2].Inf;
	pg=Pol.D.Tam[u1].Tam[u2+1].Inf;
	gp=Pol.D.Tam[u1+1].Tam[u2].Inf;
	gg=Pol.D.Tam[u1+1].Tam[u2+1].Inf;
	
	for(i=0;i<=quant;i++){
		for(j=0;j<2;j++)
			M[a+i][j]=	((M[pp+i][j])*(1-Va1)*(1-Va2))+
						((M[pg+i][j])*(1-Va1)*Va2)+
						(M[gp+i][j]*Va1*(1-Va2))+
						(M[gg+i][j]*Va1*Va2);
	}
}

void Ajusta3V(struct Des3V Pol){								//Faz a interpolacao dos vertices
	long int u1,u2,u3,i,j,quant,ppp,ppg,pgp,pgg,gpp,gpg,ggp,ggg,a;
	float Va1,Va2,Va3;
	a =Pol.D.Aux.Inf;
	
	quant = (Pol.D.Aux.Sup) - a;
	
	if(Pol.V1<0) {	u1=0; Va1=1+Pol.V1;
	}else{			u1=1; Va1=Pol.V1;
	}
	if(Pol.V2<0) {	u2=0; Va2=1+Pol.V2;
	}else{			u2=1; Va2=Pol.V2;
	}
	if(Pol.V3<0) {	u3=0; Va3=1+Pol.V3;
	}else{			u3=1; Va3=Pol.V3;
	}

	ppp=Pol.D.Tam[u1].Tam[u2].Tam[u3].Inf;
	ppg=Pol.D.Tam[u1].Tam[u2].Tam[u3+1].Inf;
	pgp=Pol.D.Tam[u1].Tam[u2+1].Tam[u3].Inf;
	pgg=Pol.D.Tam[u1].Tam[u2+1].Tam[u3+1].Inf;
	gpp=Pol.D.Tam[u1+1].Tam[u2].Tam[u3].Inf;
	gpg=Pol.D.Tam[u1+1].Tam[u2].Tam[u3+1].Inf;
	ggp=Pol.D.Tam[u1+1].Tam[u2+1].Tam[u3].Inf;
	ggg=Pol.D.Tam[u1+1].Tam[u2+1].Tam[u3+1].Inf;
	
	for(i=0;i<=quant;i++){
		for(j=0;j<2;j++)
			M[a+i][j]=	((M[ppp+i][j])*(1-Va1)*(1-Va2)*(1-Va3))+
						((M[ppg+i][j])*(1-Va1)*(1-Va2)*(Va3))+
						((M[pgp+i][j])*(1-Va1)*(Va2)*(1-Va3))+
						((M[pgg+i][j])*(1-Va1)*(Va2)*(Va3))+
						((M[gpp+i][j])*(Va1)*(1-Va2)*(1-Va3))+
						((M[gpg+i][j])*(Va1)*(1-Va2)*(Va3))+
						((M[ggp+i][j])*(Va1)*(Va2)*(1-Va3))+
						((M[ggg+i][j])*(Va1)*(Va2)*(Va3));
	}
}

void Associa2V(struct Des2V Pol[],int Quant,float V1,float V2){
	int i;
	for(i=0;i<Quant;i++){
		Pol[i].V1=V1;
		Pol[i].V2=V2;
		Ajusta2V(Pol[i]);
	}
}

void Associa3V(struct Des3V Pol[],int Quant,float V1,float V2,float V3){
	int i;
	for(i=0;i<Quant;i++){
		Pol[i].V1=V1;
		Pol[i].V2=V2;
		Pol[i].V3=V3;
		Ajusta3V(Pol[i]);
	}
}

void Valor(char *s1,char *s2){
	int i;
	for(i=0;i<8;i++) s2[i]=s1[i];
	s2[8]='\0';
}

void Leitura(int x,int y,int tam, char *str){
	glColor3f(1,1,1);
	glBegin(GL_POLYGON);
		glVertex2f(x+10,y+130);
		glVertex2f(x+10,y+180);
		glVertex2f(x+190,y+180);
		glVertex2f(x+190,y+130);                           
	glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x+10,y+130);
		glVertex2f(x+10,y+180);
		glVertex2f(x+190,y+180);
		glVertex2f(x+190,y+130);                           
	glEnd();
	DesenhaTexto(x+20,y+150,1,str);	
}

void TeclasEspeciais(int key, int x, int y){

}

void GerenciaTeclado(unsigned char key, int x, int y){
	int tamanho=strlen(Morfo.Nome);
	if(!strcmp("Corpo-Virtual",Grupo)){
		if(key==8){
			if(tamanho) Morfo.Nome[tamanho-1]='\0';
		}
		else if(tamanho<12)Morfo.Nome[tamanho]=key;
	}
	glutPostRedisplay();
}

void Abrir(char *Nome,char *s);

void Arquivo(char *s){
	int x=420,y=220;
	char Funcao[10]; 

	if(!strcmp("Abrir",s)){
		glColor3f(0.8,0.8,0.8);
		glBegin(GL_POLYGON);
			glVertex2f(x,y);
			glVertex2f(x,y+100);
			glVertex2f(x+100,y+200);
			glVertex2f(x+200,y+200);
			glVertex2f(x+200,y+100);
			glVertex2f(x+100,y);                           
		glEnd();
		glColor3f(0,0,0);
		glBegin(GL_LINE_LOOP);
			glVertex2f(x,y);
			glVertex2f(x,y+100);
			glVertex2f(x+100,y+200);
			glVertex2f(x+200,y+200);
			glVertex2f(x+200,y+100);               
			glVertex2f(x+100,y);
		glEnd();
		Leitura(x,y,15,Morfo.Nome);
		Botao(x,y+60,"Abrir",Funcao);
		Botao(x,y-10,"Cancela",Funcao);
		if(!strcmp(Funcao,"Abrir")) Abrir(Morfo.Nome,s);
		if(!strcmp(Funcao,"Cancela")) strcpy(s,"");
	}

	if(!strcmp("Salvar",s)){
		glColor3f(0.8,0.8,0.8);
		glBegin(GL_POLYGON);
			glVertex2f(x,y);
			glVertex2f(x,y+100);
			glVertex2f(x+100,y+200);
			glVertex2f(x+200,y+200);
			glVertex2f(x+200,y+100);
			glVertex2f(x+100,y);                           
		glEnd();
		glColor3f(0,0,0);
		glBegin(GL_LINE_LOOP);
			glVertex2f(x,y);
			glVertex2f(x,y+100);
			glVertex2f(x+100,y+200);
			glVertex2f(x+200,y+200);
			glVertex2f(x+200,y+100);               
			glVertex2f(x+100,y);
		glEnd();
		Leitura(x,y,15,Morfo.Nome);
		Botao(x,y+60,"Salvar",Funcao);
		Botao(x,y-10,"Cancela",Funcao);
		if(!strcmp(Funcao,"Salvar")) Salvar(Morfo.Nome,s);
		if(!strcmp(Funcao,"Cancela")) strcpy(s,"");
	}
}

void Seletor(int x,int y,int *Dado,const char *s){
	int dx=100,dy=-7;//tamanho da barra

	glColor3f(0.8,0.8,0.8);//Barra Trazeira
	
	Elipse(x,y+27);

	glColor3f(0,0,0);
	
	DesenhaTexto(x+10,y+40,20,s);

	if(*Dado==1) glColor3f(0.3,0.3,0.3);
	else glColor3f(0.8,0.8,0.8);

	glBegin(GL_POLYGON);
		glVertex2f(x+20,y+12);
		glVertex2f(x+20,y+32);
		glVertex2f(x+40,y+32);
		glVertex2f(x+40,y+12);                           
	glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x+20,y+12);
		glVertex2f(x+20,y+32);
		glVertex2f(x+40,y+32);
		glVertex2f(x+40,y+12);                           
	glEnd();

	if(*Dado==0) glColor3f(0.3,0.3,0.3);
	else glColor3f(0.8,0.8,0.8);

	glBegin(GL_POLYGON);
		glVertex2f(x+60,y+12);
		glVertex2f(x+60,y+32);
		glVertex2f(x+80,y+32);
		glVertex2f(x+80,y+12);                           
	glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
		glVertex2f(x+60,y+12);
		glVertex2f(x+60,y+32);
		glVertex2f(x+80,y+32);
		glVertex2f(x+80,y+12);                           
	glEnd();

	if((mouse.x>x+20)&&(mouse.x<x+40)&&(mouse.y>y+10)&&(mouse.y<y+30)&&(mouse.b)){
		*Dado=1;
	}

	if((mouse.x>x+60)&&(mouse.x<x+80)&&(mouse.y>y+10)&&(mouse.y<y+30)&&(mouse.b)){
		*Dado=0;
	}
}

float Barra(int x,int y,int *p,const char *s){//cordenadas da barra
	int dx=100,dy=-7;//tamanho da barra
	int dbx=10,dby=-3;//tamanho do botao
	int x1,x2,y1,y2;//coordenadas auxilares do botao
    int dmx;//tamanho do medidor

	Elipse(x,y);

	glColor3f(0,0,0);

	DesenhaTexto(x,y+10,20,s);

    if((mouse.x>x)&&(mouse.x<(x+dx))&&(mouse.y>(y+dy))&&(mouse.y<y-dy)&&(mouse.b)){//Botao da Barra
		*p=mouse.x-(x+(dx/2));
	}

	if(*p>50)  *p=50;//atualizando variaveis
	if(*p<-50) *p=-50;
 	dmx=*p;
  
	x1=x+dmx+(dx/2)-dbx;
	x2=x+dmx+(dx/2)+dbx;
	y1=y+dby*3;
	y2=y-dby;
	
	glColor3f(0.3,0.3,0.3);//parte escura
	glBegin(GL_POLYGON);
               glVertex2f(x,y);
               glVertex2f(x+dx,y);
               glVertex2f(x+dx,y+dy);
               glVertex2f(x,y+dy);               
    glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
               glVertex2f(x,y);
               glVertex2f(x+dx,y);
               glVertex2f(x+dx,y+dy);
               glVertex2f(x,y+dy);               
    glEnd();
	glColor3f(0.7,0.7,0.7);//parte clara
	glBegin(GL_POLYGON);
               glVertex2f(x,y);
               glVertex2f(x+dmx+(dx/2),y);
               glVertex2f(x+dmx+(dx/2),y+dy);
               glVertex2f(x,y+dy);               
    glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
               glVertex2f(x,y);
               glVertex2f(x+dmx+(dx/2),y);
               glVertex2f(x+dmx+(dx/2),y+dy);
               glVertex2f(x,y+dy);               
    glEnd();
	glColor3f(0.7,0.7,0.7);//Botao
	glBegin(GL_POLYGON);
               glVertex2f(x1,y2);
               glVertex2f(x2,y2);
               glVertex2f(x2,y1);
               glVertex2f(x1,y1);               
    glEnd();
	glColor3f(0,0,0);
	glBegin(GL_LINE_LOOP);
               glVertex2f(x1,y2);
               glVertex2f(x2,y2);
               glVertex2f(x2,y1);
               glVertex2f(x1,y1);      
    glEnd();
	return (float)2*dmx/dx;
}


void Proporcao(float valor,float *Co,float *Ca){//Ajusta a proporcao entre o corpo e a cabeca
	if(valor <0){
		*Co=(80*(1+valor))+(36.34*(-valor));
		*Ca=(80*(1+valor))+(51.8*(-valor));
	}else{
		*Co=(80*(1-valor))+(111.4*(valor));
		*Ca=(80*(1-valor))+(96.31*(valor));
	}
}

//grupo  gera suas interpolacoes


void DesenhaGrupo2V(int Qual, struct Des2V Pol[],int Quant){//Desenha grupo de poligonos
	int i;
	for(i=0;i<Quant;i++)
		DesPolig2V(Qual,Pol[i]);
}

void DesenhaGrupo3V(int Qual, struct Des3V Pol[],int Quant){//Desenha grupo de poligonos
	int i;
	for(i=0;i<Quant;i++)
		DesPolig3V(Qual,Pol[i]);
}

void Importa2V(struct Des2V Lista[], const char *nome){	//importa de arquivos, grupo de poligonos para o vetor
											//M e registra seus limites
	
	int i;												//seletor de sinalizador
	int j;												//Contador de vertices do poligono
	int casas;											//Ajuste para QT de Algarismos
	int figura;											//figura corrente
	int nArq=0,nV1,nV2;									//numero do arquivo corrente
	int TVert,TVertAnt;									//Tipo de vertice atual e anterior

	//sinalizadores: no, intercecao, novo poligono, curva fechada 0,1,2,3
	static const char *simbo[]={"		*SHAPE_VERTEX_KNOT","		*SHAPE_VERTEX_INTE",
						  "		*SHAPE_VERTEXCOUNT","		*SHAPE_CLOSED\n"};
	
	static const char *fim[]={"-1-1.ASE","0-1.ASE","1-1.ASE",//Finalizadores p/ arquivos 2V
						"-10.ASE", "00.ASE", "10.ASE",
						"-11.ASE", "01.ASE", "11.ASE"};

	FILE *arq;												//Auxiliares p/ leitura do arquivo
	//FILE *debug;//debug
	char s[25],s2[10],s3[10];									
	char limpo[100]="";
	
	for(nArq=0;nArq<9;nArq++){
		limpo[0]='\0';
		strcat(limpo,nome);
		strcat(limpo,fim[nArq]);

		arq=fopen(limpo,"rt");
		
		/*limpo[0]='\0';//debug
		strcat(limpo,"bugs/debug_");
		strcat(limpo,nome);
		strcat(limpo,fim[nArq]);
		debug=fopen(limpo,"wt");		
		fputs(limpo,debug);fputs("\n",debug);//debug*/

		i=0;
		j=0;
		casas=0;
		figura=-1;
		TVert=0;
		TVertAnt=1;

		nV2=nArq/3;														//Primeira e segunda vaiaveis
		nV1=nArq-(nV2*3);

		while(!(feof(arq))){
		  	fgets(s,21,arq);
			for(i=0;i<4;i++)
				if(!strcmp(s,simbo[i])){
					if(i==2){											//Comando mudanca de poligono
						j=0;											//Recomeca a contagem
						if(figura>-1){
							Lista[figura].D.Tam[nV1].Tam[nV2].Sup=topo-1;				//Seta Limite superior do poligono
							//fputs("fim",debug);fputs("\n",debug);//debug
							if(nArq==8){
								Lista[figura].D.Aux.Inf=topo;//Aloca espaco para a variavel auxiliar
								topo+= (Lista[figura].D.Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Inf)+1;
								Lista[figura].D.Aux.Sup=topo-1;	
							}
						}
						figura++;										//Muda a figura
						TVertAnt=1;
						Lista[figura].D.Tam[nV1].Tam[nV2].Inf=topo;		//Seta Limite inferior do poligono
						//fputs("comeco",debug);fputs("\n",debug);//debug
					}else 
						if(i==3){										//Comando de poligono fechado
							if(nArq==0) Lista[figura+1].Fechado=1;		//A figura que vira e fechada
						}else{
							if(i==0) fgets(s2,4+casas,arq);				//limpa espaco entre as variaveis
							if(i==1) fgets(s2,6+casas,arq);
							fgets(s,8,arq);								//Captura x
							if(s[0]=='-'){								//Ajusta caso negativo
								fgets(s2,2,arq);
								strcat(s,s2);
							}
							fgets(s2,9,arq);							//Captura y
							if(s2[1]=='-'){								//Ajusta caso negativo
								fgets(s3,2,arq);
								strcat(s2,s3);
							}
							TVert=i;
							if((TVert==0) && (TVertAnt==0)){			//Verifica se ha interpoladores entre o vertice atual e o anterior
								int cont;
								for(cont=0;cont<6;cont++){				//Adiciona interpoladores
									M[topo+cont][0]=((float)(cont+1)/7)*(M[topo-1][0])+((float)(6-cont)/7)*atof(s);
									M[topo+cont][1]=((float)(cont+1)/7)*(M[topo-1][1])+((float)(6-cont)/7)*atof(s2);
								}
								topo=topo+6;
							}
							M[topo][0]=atof(s);				//Comando de insercao em x
							//fputs(s,debug);//debug
												
							M[topo][1]=atof(s2);			//Comando de insercao em y						
							//fputs(s,debug);fputs("\n",debug);//debug
							TVertAnt=TVert;
							j++;								//incrementa o cont de vertices
							topo++;								//incrementa o topo da memoria
						}
				}
			if(j<10) casas=0;
			if(j>9) casas=1;
			if(j>99) casas=2;
		}
		Lista[figura].D.Tam[nV1].Tam[nV2].Sup=topo-1;							//Seta Limite superior do poligono
		if(nArq==8){
			Lista[figura].D.Aux.Inf=topo;//Aloca espaco para a variavel auxiliar
			topo+= (Lista[figura].D.Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Inf)+1;
			Lista[figura].D.Aux.Sup=topo-1;	
		}
		//fputs("fim",debug);fputs("\n",debug);//debug
		fclose(arq);											//Fecha Arquivo
		//fclose(debug);//debug
	}
}

void Importa3V(struct Des3V Lista[], const char *nome){

	int i;												//seletor de sinalizador
	int j;												//Contador de vertices do poligono
	int casas;											//Ajuste para QT de Algarismos
	int figura;											//figura corrente
	int nArq=0,nV1,nV2,nV3;								//numero do arquivo corrente
	int TVert,TVertAnt;									//Tipo de vertice atual e anterior

	//sinalizadores: no, intercecao, novo poligono, curva fechada 0,1,2,3
	static const char *simbo[]={"		*SHAPE_VERTEX_KNOT","		*SHAPE_VERTEX_INTE",
						  "		*SHAPE_VERTEXCOUNT","		*SHAPE_CLOSED\n"};
	
	static const char *fim[]={"-1-1-1.ASE","0-1-1.ASE","1-1-1.ASE"//Finalizadores p/ arquivos 3V
					   ,"-10-1.ASE", "00-1.ASE", "10-1.ASE"
					   ,"-11-1.ASE", "01-1.ASE", "11-1.ASE"
					   
					   ,"-1-10.ASE","0-10.ASE","1-10.ASE"
					   ,"-100.ASE", "000.ASE", "100.ASE"
					   ,"-110.ASE", "010.ASE", "110.ASE"

					   ,"-1-11.ASE","0-11.ASE","1-11.ASE"
					   ,"-101.ASE", "001.ASE", "101.ASE"
					   ,"-111.ASE", "011.ASE", "111.ASE"};
	FILE *arq;												//Auxiliares p/ leitura do arquivo
	//FILE *debug;//debug
	char s[25],s2[10],s3[10];									
	char limpo[100]="";
	
	for(nArq=0;nArq<27;nArq++){
		limpo[0]='\0';
		strcat(limpo,nome);
		strcat(limpo,fim[nArq]);

		arq=fopen(limpo,"rt");
		
		/*limpo[0]='\0';//debug
		strcat(limpo,"bugs/debug_");
		strcat(limpo,nome);
		strcat(limpo,fim[nArq]);
		debug=fopen(limpo,"wt");		
		fputs(limpo,debug);fputs("\n",debug);//debug*/

		i=0;
		j=0;
		casas=0;
		figura=-1;
		TVert=0;
		TVertAnt=1;
		
		nV3=nArq/9;						//Primeira e segunda e terceira vaiaveis
		nV2=(nArq-(nV3*9))/3;														
		nV1=(nArq-(nV3*9))-(nV2*3);

		while(!(feof(arq))){
		  	fgets(s,21,arq);
			for(i=0;i<4;i++)
				if(!strcmp(s,simbo[i])){
					if(i==2){											//Comando mudanca de poligono
						j=0;											//Recomeca a contagem
						if(figura>-1){
							Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Sup=topo-1;//Seta Limite superior do poligono
							//fputs("fim",debug);fputs("\n",debug);//debug
							if (nArq==26){
								Lista[figura].D.Aux.Inf=topo;//Aloca espaco para a variavel auxiliar
								topo+= (Lista[figura].D.Tam[0].Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Tam[0].Inf)+1;
								Lista[figura].D.Aux.Sup=topo-1;	
							}
						}
						figura++;										//Muda a figura
						TVertAnt=1;
						Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Inf=topo;		//Seta Limite inferior do poligono
						//fputs("comeco",debug);fputs("\n",debug);//debug
					}else 
						if(i==3){										//Comando de poligono fechado
							if(nArq==0) Lista[figura+1].Fechado=1;		//A figura que vira e fechada
						}else{
							if(i==0) fgets(s2,4+casas,arq);				//limpa espaco entre as variaveis
							if(i==1) fgets(s2,6+casas,arq);
							fgets(s,8,arq);								//Captura x
							if(s[0]=='-'){								//Ajusta caso negativo
								fgets(s2,2,arq);
								strcat(s,s2);
							}
							fgets(s2,9,arq);							//Captura y
							if(s2[1]=='-'){								//Ajusta caso negativo
								fgets(s3,2,arq);
								strcat(s2,s3);
							}
							TVert=i;
							if((TVert==0) && (TVertAnt==0)){			//Verifica se ha interpoladores entre o vertice atual e o anterior
								int cont;
								for(cont=0;cont<6;cont++){				//Adiciona interpoladores
									M[topo+cont][0]=((float)(cont+1)/7)*(M[topo-1][0])+((float)(6-cont)/7)*atof(s);
									M[topo+cont][1]=((float)(cont+1)/7)*(M[topo-1][1])+((float)(6-cont)/7)*atof(s2);
								}
								topo=topo+6;
							}
							M[topo][0]=atof(s);				//Comando de insercao em x
							//fputs(s,debug);//debug
												
							M[topo][1]=atof(s2);			//Comando de insercao em y						
							//fputs(s,debug);fputs("\n",debug);//debug
							TVertAnt=TVert;
							j++;								//incrementa o cont de vertices
							topo++;								//incrementa o topo da memoria
						}
				}
			if(j<10) casas=0;
			if(j>9) casas=1;
			if(j>99) casas=2;
		}
		Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Sup=topo-1;							//Seta Limite superior do poligono
		if (nArq==26){
			Lista[figura].D.Aux.Inf=topo;//Aloca espaco para a variavel auxiliar
			topo+= (Lista[figura].D.Tam[0].Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Tam[0].Inf)+1;
			Lista[figura].D.Aux.Sup=topo-1;	
		}
		//fputs("fim",debug);fputs("\n",debug);//debug*/
		fclose(arq);											//Fecha Arquivo
		//fclose(debug);//debug
	}
}

void CorZero(){
	int i;
	if((P.Cabelo[0].Quant == 0)&&(P.Cabelo[1].Quant==0)&&(P.Cabelo[2].Quant==0)&&(P.Cabelo[3].Quant==0)){
		for(i=0;i<4;i++) P.Cabelo[i].Quant=1;
	}
	if((P.Iris[0].Quant == 0)&&(P.Iris[1].Quant==0)&&(P.Iris[2].Quant==0)&&(P.Iris[3].Quant==0)){
		for(i=0;i<4;i++) P.Iris[i].Quant=1;
	}
	if((P.Pele[0].Quant == 0)&&(P.Pele[1].Quant==0)&&(P.Pele[2].Quant==0)&&(P.Pele[3].Quant==0)){
		for(i=0;i<4;i++) P.Pele[i].Quant=1;
	}
}

void MoveMouseBotaoPressionado(int x,int y){
    mouse.x_ant=mouse.x;
	mouse.y_ant=mouse.y;
	mouse.x=x;
	mouse.y=(Janela.y-y);
	glutPostRedisplay();
}

void MoveMouse(int x,int y){
    mouse.x_ant=mouse.x;
	mouse.y_ant=mouse.y;
	mouse.x=x;
	mouse.y=(Janela.y-y);
	glutPostRedisplay();
}

void GerenciaMouse(int button, int state, int x, int y){		
    if (button == GLUT_LEFT_BUTTON)
         if (state == GLUT_DOWN) 
			mouse.b=1;
		 else mouse.b=0;
	glutPostRedisplay();
}

void AlteraTamanhoJanela(GLsizei L, GLsizei A){
     if(A == 0) A = 1;
	 if(L == 0) L = 1;
     glViewport(0, 0, L, A);
     glMatrixMode(GL_PROJECTION);
     glLoadIdentity();
     if (48*L < 64*A)
		gluOrtho2D (0.0f, Janela.Max_x, 0.0f, Janela.Max_y);
     else
		gluOrtho2D (0.0f, Janela.Max_x, 0.0f, Janela.Max_y);
	 
	 Janela.x=L;
	 Janela.y=A;
}

void SetaCor(struct Cor *C,float R,float G,float B){
	(*C).R=R;
	(*C).G=G;
	(*C).B=B;
}

void Colore2V(struct Des2V *Poligono,struct Cor Preenchimento){
	(*Poligono).C.R=Preenchimento.R;
	(*Poligono).C.G=Preenchimento.G;
	(*Poligono).C.B=Preenchimento.B;
}

void Colore3V(struct Des3V *Poligono,struct Cor Preenchimento){
	(*Poligono).C.R=Preenchimento.R;
	(*Poligono).C.G=Preenchimento.G;
	(*Poligono).C.B=Preenchimento.B;
}

void ColoreGrupo2V(struct Des2V Poligono[],struct Cor Preenchimento,int Quant){
	int i;
	for(i=0;i<Quant;i++){
		Poligono[i].C.R=Preenchimento.R;
		Poligono[i].C.G=Preenchimento.G;
		Poligono[i].C.B=Preenchimento.B;
	}
}

void ColoreGrupo3V(struct Des3V Poligono[],struct Cor Preenchimento,int Quant){
	int i;
	for(i=0;i<Quant;i++){
		Poligono[i].C.R=Preenchimento.R;
		Poligono[i].C.G=Preenchimento.G;
		Poligono[i].C.B=Preenchimento.B;
	}
}

struct Cor MisturaCor(struct Cor Cor1,struct Cor Cor2,float t){
	struct Cor Aux;
	Aux.R=(Cor1.R)*(1-t)+(Cor2.R)*t;
	Aux.G=(Cor1.G)*(1-t)+(Cor2.G)*t;
	Aux.B=(Cor1.B)*(1-t)+(Cor2.B)*t;
	return Aux;
}

void Abrir(char *Nome,char *s){
	FILE *arq;									
	char texto[1000],aux1[1000],aux2[1000];
	const char *Extencao=".xml";
	const char *Prefixo="Arquivos/";
	char Limpo[50]="";

	strcat(Limpo,Prefixo);
	strcat(Limpo,Nome);
	strcat(Limpo,Extencao);

	if((arq=fopen(Limpo,"rt"))==NULL){
	}else{
		float g_tronco, g_pernas, m_tronco, m_pernas, g_face;
		int inicio;
		char sexo;
		struct Cor CAux;
		SetaCor(&CAux,1,1,1);//Cor Branca

		Arq_Ler(arq,texto);

		{//Sexo
			inicio=strstr(texto,"sexo")-texto+6;
			sexo=texto[inicio];
			if(sexo=='f') Morfo.Sexo=0;
			else Morfo.Sexo=1;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Altura
			Atributo(texto,"altura",aux1);
			Valor(aux1,aux2);
			Morfo.Altura.Valor = atof(aux2);
			Morfo.Altura.Desloc=(int)(Morfo.Altura.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Seios
			Atributo(texto,"seios",aux1);
			Valor(aux1,aux2);
			Morfo.TamPeitos.Valor = atof(aux2);
			Morfo.TamPeitos.Desloc=(int)(Morfo.TamPeitos.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculatura
			Atributo(texto,"musculos",aux1);
			Valor(aux1,aux2);
			Morfo.Musculos.Valor = atof(aux2);
			Morfo.Musculos.Desloc=(int)(Morfo.Musculos.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculo tronco
			Atributo(texto,"musculos",aux1);
			Atributo(aux1,"tronco",aux2);
			Morfo.MuscTronco.Valor = atof(aux2);
			m_tronco=(Morfo.Musculos.Valor + Morfo.MuscTronco.Valor)/2;
			Morfo.MuscTronco.Desloc=(int)(Morfo.MuscTronco.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculo Perna
			Atributo(texto,"musculos",aux1);
			Atributo(aux1,"pernas",aux2);
			Morfo.MuscPernas.Valor = atof(aux2);
			m_pernas=(Morfo.Musculos.Valor + Morfo.MuscPernas.Valor)/2;
			Morfo.MuscPernas.Desloc=(int)(Morfo.MuscPernas.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura
			Atributo(texto,"gordura",aux1);
			Valor(aux1,aux2);
			Morfo.Gordura.Valor = atof(aux2);
			Morfo.Gordura.Desloc=(int)(Morfo.Gordura.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Tronco
			Atributo(texto,"gordura",aux1);
			Atributo(aux1,"tronco",aux2);
			Morfo.GordTronco.Valor = atof(aux2);
			g_tronco=(Morfo.Gordura.Valor + Morfo.GordTronco.Valor)/2;
			Morfo.GordTronco.Desloc=(int)(Morfo.GordTronco.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Pernas
			Atributo(texto,"gordura",aux1);
			Atributo(aux1,"pernas",aux2);
			Morfo.GordPernas.Valor = atof(aux2);
			g_pernas=(Morfo.Gordura.Valor + Morfo.GordPernas.Valor)/2;
			Morfo.GordPernas.Desloc=(int)(Morfo.GordPernas.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Face
			Atributo(texto,"gordura",aux1);
			Atributo(aux1,"face",aux2);
			Morfo.GordFace.Valor = atof(aux2);
			g_face=(Morfo.Gordura.Valor + Morfo.GordFace.Valor)/2;
			Morfo.GordFace.Desloc=(int)(Morfo.GordFace.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Queixo
			Atributo(texto,"queixo",aux1);
			Valor(aux1,aux2);
			Morfo.Queixo.Valor = atof(aux2);
			Morfo.Queixo.Desloc=(int)(Morfo.Queixo.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Boca
			Atributo(texto,"boca",aux1);
			Valor(aux1,aux2);
			Morfo.TamBoca.Valor = atof(aux2);
			Morfo.TamBoca.Desloc=(int)(Morfo.TamBoca.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Boca
			Atributo(texto,"boca",aux1);
			Atributo(aux1,"largura",aux2);
			Morfo.LarBoca.Valor = atof(aux2);
			Morfo.LarBoca.Desloc=(int)(Morfo.LarBoca.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Olhos
			Atributo(texto,"olhos",aux1);
			Valor(aux1,aux2);
			Morfo.TamOlhos.Valor = atof(aux2);
			Morfo.TamOlhos.Desloc=(int)(Morfo.TamOlhos.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Boca
			Atributo(texto,"olhos",aux1);
			Atributo(aux1,"inclinacao",aux2);
			Morfo.IncOlhos.Valor = atof(aux2);
			Morfo.IncOlhos.Desloc=(int)(Morfo.IncOlhos.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Nariz
			Atributo(texto,"nariz",aux1);
			Valor(aux1,aux2);
			Morfo.TamNariz.Valor = atof(aux2);
			Morfo.TamNariz.Desloc=(int)(Morfo.TamNariz.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Nariz
			Atributo(texto,"nariz",aux1);
			Atributo(aux1,"largura",aux2);
			Morfo.LarNariz.Valor = atof(aux2);
			Morfo.LarNariz.Desloc=(int)(Morfo.LarNariz.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Inclinacao Nariz
			Atributo(texto,"nariz",aux1);
			Atributo(aux1,"inclinacao",aux2);
			Morfo.IncNariz.Valor = atof(aux2);
			Morfo.IncNariz.Desloc=(int)(Morfo.IncNariz.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Cabelos
			Atributo(texto,"cabelos",aux1);
			Valor(aux1,aux2);
			Morfo.TamCabelo.Valor = atof(aux2);
			Morfo.TamCabelo.Desloc=(int)(Morfo.TamCabelo.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Ondulacao Cabelos
			Atributo(texto,"cabelos",aux1);
			Atributo(aux1,"ondulacao",aux2);
			Morfo.OndCabelo.Valor = atof(aux2);
			Morfo.OndCabelo.Desloc=(int)(Morfo.OndCabelo.Valor*50);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Cor da Pele
			Atributo(texto,"pele",aux1);

			Atributo(aux1,"branca",aux2);
			P.Pele[0].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"indigena",aux2);
			P.Pele[1].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"negra",aux2);
			P.Pele[2].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"oriental",aux2);
			P.Pele[3].Quant = atof(aux2);
			strcpy(aux2,"");

			strcpy(aux1,"");
		}
		{//Cor dos Cabelos
			Atributo(texto,"cabelos",aux1);

			Atributo(aux1,"negros",aux2);
			P.Cabelo[0].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"castanhos",aux2);
			P.Cabelo[1].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"loiros",aux2);
			P.Cabelo[2].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"ruivos",aux2);
			P.Cabelo[3].Quant = atof(aux2);
			strcpy(aux2,"");

			strcpy(aux1,"");
		}
		{//Cor dos Olhos
			Atributo(texto,"olhos",aux1);

			Atributo(aux1,"negros",aux2);
			P.Iris[0].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"verdes",aux2);
			P.Iris[1].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"azuis",aux2);
			P.Iris[2].Quant = atof(aux2);
			strcpy(aux2,"");

			Atributo(aux1,"castanhos",aux2);
			P.Iris[3].Quant = atof(aux2);
		}
		
		{//Associa Altura
			Proporcao(Morfo.Altura.Valor,&Zoom.Corpo,&Zoom.Face);
		}
		{// Associa Fisico
			Associa2V(Mulher.Bracos, 4,m_tronco,g_tronco);
			Associa2V(Mulher.Pernas,10,m_pernas,g_pernas);
			Associa2V(Mulher.Pes    ,8,m_pernas,g_pernas);
			Associa2V(Mulher.Tronco, 5,m_tronco,g_tronco);
			Associa2V(Mulher.Bacia , 2,m_pernas,g_pernas);
			Associa3V(Mulher.Peitos, 6,Morfo.TamPeitos.Valor,m_tronco,g_tronco);

			Associa2V(Mulher.Cabeca, 5, Morfo.Queixo.Valor, g_face);
		}{
			Associa2V(Homem.Bracos, 4,m_tronco,g_tronco);
			Associa2V(Homem.Pernas,10,m_pernas,g_pernas);
			Associa2V(Homem.Pes    ,8,m_pernas,g_pernas);
			Associa2V(Homem.Tronco, 5,m_tronco,g_tronco);
			Associa2V(Homem.Bacia , 2,m_pernas,g_pernas);
			Associa2V(Homem.Peitoral, 6,m_tronco,g_tronco);

			Associa2V(Homem.Cabeca, 5, Morfo.Queixo.Valor, g_face);
		}
		{//Associa Face
			Associa2V(Mulher.Cabeca, 5, Morfo.Queixo.Valor, g_face);
			Associa2V(Mulher.Boca,   9, Morfo.TamBoca.Valor, Morfo.LarBoca.Valor);
			Associa3V(Mulher.Nariz,  6, Morfo.TamNariz.Valor, Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
			Associa2V(Mulher.Olhos, 14, Morfo.TamOlhos.Valor, Morfo.IncOlhos.Valor);
		}{
			Associa2V(Homem.Cabeca, 5, Morfo.Queixo.Valor, g_face);
			Associa2V(Homem.Boca,   3, Morfo.TamBoca.Valor, Morfo.LarBoca.Valor);
			Associa3V(Homem.Nariz,  6, Morfo.TamNariz.Valor, Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
			Associa2V(Homem.Olhos, 12, Morfo.TamOlhos.Valor, Morfo.IncOlhos.Valor);
		}
		{//Associa Cabelos
			Associa2V(CabeloFem.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloFem.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}{
			Associa2V(CabeloMasc.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloMasc.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}
		{//Colore
			CorZero();//Gerencia o caso de todas as cores serem 0

			BalanciaCor(&Cores.Pele,P.Pele);
			BalanciaCor(&Cores.Cabelo,P.Cabelo);
			BalanciaCor(&Cores.Iris,P.Iris);

			ColoreGrupo2V(Mulher.Bracos,Cores.Pele,4);
			ColoreGrupo2V(Mulher.Pernas,Cores.Pele,10);
			ColoreGrupo2V(Mulher.Pes,Cores.Pele,8);
			ColoreGrupo2V(Mulher.Tronco,Cores.Pele,5);
			ColoreGrupo2V(Mulher.Bacia, Cores.Pele,2);
			ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);

			ColoreGrupo2V(Mulher.Cabeca,Cores.Pele,5);
			Colore3V(&Mulher.Nariz[5],Cores.Pele);
			ColoreGrupo2V(Mulher.Boca,MisturaCor(Cores.Pele,Cores.Batom,0.3),9);//Mistura o Batom com a cor da pele
			Colore2V(&Mulher.Boca[8],MisturaCor(MisturaCor(Cores.Pele,Cores.Batom,0.3),CAux,0.3));//Da o reflexo da boca

			ColoreGrupo2V(CabeloFem.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloFem.Cabelof,Cores.Cabelo,5);

			Colore2V(&Mulher.Olhos[8],Cores.Iris);
			Colore2V(&Mulher.Olhos[9],Cores.Iris);
			Colore2V(&Mulher.Olhos[12],MisturaCor(Cores.Iris,CAux,0.4));
			Colore2V(&Mulher.Olhos[13],MisturaCor(Cores.Iris,CAux,0.4));
		}{
			ColoreGrupo2V(Homem.Bracos,Cores.Pele,4);
			ColoreGrupo2V(Homem.Pernas,Cores.Pele,10);
			ColoreGrupo2V(Homem.Pes,Cores.Pele,8);
			ColoreGrupo2V(Homem.Tronco,Cores.Pele,5);
			ColoreGrupo2V(Homem.Bacia, Cores.Pele,2);
			ColoreGrupo2V(Homem.Peitoral,Cores.Pele,6);

			ColoreGrupo2V(Homem.Cabeca,Cores.Pele,5);
			Colore3V(&Homem.Nariz[5],Cores.Pele);

			ColoreGrupo2V(CabeloMasc.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloMasc.Cabelof,Cores.Cabelo,5);

			Colore2V(&Homem.Olhos[2],Cores.Iris);
			Colore2V(&Homem.Olhos[4],Cores.Iris);
			Colore2V(&Homem.Olhos[7],MisturaCor(Cores.Iris,CAux,0.4));
			Colore2V(&Homem.Olhos[8],MisturaCor(Cores.Iris,CAux,0.4));
		}

		fclose(arq);
		strcpy(s,"");
	}
}


    struct Cor C111;//Cor Braca
	struct Cor C000;// Cor Negra
	struct Cor C001;// Cor Azul
 
void Inicializa (void){
	
	unsigned long int i=0;

	//glEnable(GL_LINE_STIPPLE);
	//glLineStipple(3,0xcccc);
	//glShadeModel(GL_FLAT);
	//glPointSize(1000.0);
	glLineWidth(2);

	strcpy(Morfo.Nome,"");

	Morfo.Sexo=0;
    
    Morfo.Pelado=1;
    
	//Seta Valores da Tabela de Cores da Pele
	SetaCor(&P.Pele[0].Cor2,1.0 ,0.9 ,0.8);
	SetaCor(&P.Pele[1].Cor2,0.8 ,0.4 ,0.2);
	SetaCor(&P.Pele[2].Cor2,0.3 ,0.1 ,0);
	SetaCor(&P.Pele[3].Cor2,1.0 ,0.87,0.55);
	
	P.Pele[0].Quant=1;
	P.Pele[1].Quant=1;
	P.Pele[2].Quant=1;
	P.Pele[3].Quant=1;


	BalanciaCor(&Cores.Pele,P.Pele);//Seta a Cor atual da pele
	
	SetaCor(&P.Iris[0].Cor2,0    ,0   ,0);//Seta Valores da Tabela de Cores da Pele
	SetaCor(&P.Iris[1].Cor2,0    ,0.5 ,0);
	SetaCor(&P.Iris[2].Cor2,0    ,0   ,0.7);
	SetaCor(&P.Iris[3].Cor2,0.47 ,0.27,0 );
	
	P.Iris[0].Quant=1;
	P.Iris[1].Quant=1;
	P.Iris[2].Quant=1;
	P.Iris[3].Quant=1;

	BalanciaCor(&Cores.Iris,P.Iris);

	SetaCor(&P.Cabelo[0].Cor2,0,  0,  0);
	SetaCor(&P.Cabelo[1].Cor2,0.4,0.2,0.2);
	SetaCor(&P.Cabelo[2].Cor2,1.0,1.0,0);
	SetaCor(&P.Cabelo[3].Cor2,1.0,0  ,0);

	P.Cabelo[0].Quant=1;
	P.Cabelo[1].Quant=1;
	P.Cabelo[2].Quant=1;
	P.Cabelo[3].Quant=1;

	BalanciaCor(&Cores.Cabelo,P.Cabelo);

	SetaCor(&Cores.Batom,1,0,0);
	
	
	Importa2V(Mulher.Bracos,"Mulher/Bracos");//Importa os desenhos Chaves
	Importa2V(Mulher.Pernas,"Mulher/Pernas");
	Importa2V(Mulher.Pes,"Mulher/Pes");
	Importa2V(Mulher.Tronco,"Mulher/Tronco");
	Importa2V(Mulher.Bacia,"Mulher/Bacia");
	Importa3V(Mulher.Peitos,"Mulher/Peitos");

	Importa2V(Homem.Bracos,"Homem/Bracos");
	Importa2V(Homem.Pernas,"Homem/Pernas");
	Importa2V(Homem.Pes,"Homem/Pes");
	Importa2V(Homem.Tronco,"Homem/Tronco");
	Importa2V(Homem.Bacia,"Homem/Bacia");
	Importa2V(Homem.Peitoral,"Homem/Peitoral");

	Importa2V(CabeloFem.Cabelot,"Mulher/Cabelot");
	Importa2V(CabeloFem.Cabelof,"Mulher/Cabelof");
	Importa2V(Mulher.Cabeca,"Mulher/Cabeca");
	Importa3V(Mulher.Nariz,"Mulher/Nariz");
	Importa2V(Mulher.Boca,"Mulher/Boca");
	Importa2V(Mulher.Olhos,"Mulher/Olhos");
	Importa2V(CabeloFem.Sobrancelhas,"Mulher/Sobrancelhas");
	
	Importa2V(CabeloMasc.Cabelot,"Homem/Cabelot");
	Importa2V(CabeloMasc.Cabelof,"Homem/Cabelof");
	Importa2V(Homem.Cabeca,"Homem/Cabeca");
	Importa3V(Homem.Nariz,"Homem/Nariz");
	Importa2V(Homem.Boca,"Homem/Boca");
	Importa2V(Homem.Olhos,"Homem/Olhos");
	Importa2V(CabeloMasc.Sobrancelhas,"Homem/Sobrancelhas");
	
	Importa2V(RoupaFem.Blusa,"Mulher/Roupas/Blusa");
	Importa2V(RoupaFem.Calca,"Mulher/Roupas/Calca");

	Importa2V(RoupaMasc.Blusa,"Homem/Roupas/Blusa");
	Importa2V(RoupaMasc.Calca,"Homem/Roupas/Calca");

	for(i=0;i<topo;i++){
		M[i][2]=0;
	};
	
	Mulher.Pernas[2].SContorno=1;//retira o contorno de poligonos especificos

	Mulher.Pes[2].SContorno=1;
	Mulher.Pes[3].SContorno=1;
	Mulher.Pes[6].SContorno=1;
	Mulher.Pes[7].SContorno=1;

	Mulher.Tronco[2].SContorno=1;
	Mulher.Tronco[3].SContorno=1;
	Mulher.Tronco[4].SContorno=1;

	Mulher.Bacia[0].SContorno=1;
	Mulher.Bacia[1].SContorno=1;
		
	Mulher.Peitos[2].SContorno=1;
	Mulher.Peitos[3].SContorno=1;

	Homem.Pernas[9].SContorno=1;

	Homem.Pes[2].SContorno=1;
	Homem.Pes[3].SContorno=1;
	Homem.Pes[6].SContorno=1;
	Homem.Pes[7].SContorno=1;

	Homem.Tronco[2].SContorno=1;
	Homem.Tronco[3].SContorno=1;
	Homem.Tronco[4].SContorno=1;

	Homem.Bacia[0].SContorno=1;
	Homem.Bacia[1].SContorno=1;
		
	Homem.Peitoral[2].SContorno=1;
	Homem.Peitoral[3].SContorno=1;


	Mulher.Cabeca[4].SContorno=1;

	Homem.Cabeca[4].SContorno=1;

	CabeloFem.Sobrancelhas[0].SContorno=1;
	CabeloFem.Sobrancelhas[1].SContorno=1;

	CabeloFem.Cabelot[2].SContorno=1;
	CabeloFem.Cabelof[2].SContorno=1;
	CabeloFem.Cabelof[3].SContorno=1;
	CabeloFem.Cabelof[4].SContorno=1;

	CabeloMasc.Sobrancelhas[0].SContorno=1;
	CabeloMasc.Sobrancelhas[1].SContorno=1;

	CabeloMasc.Cabelot[2].SContorno=1;
	CabeloMasc.Cabelof[2].SContorno=1;
	CabeloMasc.Cabelof[3].SContorno=1;
	CabeloMasc.Cabelof[4].SContorno=1;

	Mulher.Olhos[0].SContorno=1;
	Mulher.Olhos[1].SContorno=1;
	Mulher.Olhos[4].SContorno=1;
	Mulher.Olhos[5].SContorno=1;
	Mulher.Olhos[8].SContorno=1;
	Mulher.Olhos[9].SContorno=1;
	Mulher.Olhos[10].SContorno=1;
	Mulher.Olhos[11].SContorno=1;
	Mulher.Olhos[12].SContorno=1;
	Mulher.Olhos[13].SContorno=1;

	Homem.Olhos[0].SContorno=1;
	Homem.Olhos[1].SContorno=1;
	Homem.Olhos[2].SContorno=1;
	Homem.Olhos[4].SContorno=1;
	Homem.Olhos[5].SContorno=1;
	Homem.Olhos[6].SContorno=1;
	Homem.Olhos[7].SContorno=1;
	Homem.Olhos[8].SContorno=1;
	Homem.Olhos[9].SContorno=1;
	Homem.Olhos[10].SContorno=1;
	Homem.Olhos[11].SContorno=1;
	
	Mulher.Nariz[5].SContorno=1;

	Homem.Nariz[5].SContorno=1;

	Mulher.Boca[2].SContorno=1;
	Mulher.Boca[3].SContorno=1;
	Mulher.Boca[6].SContorno=1;
	Mulher.Boca[7].SContorno=1;
	Mulher.Boca[8].SContorno=1;

	RoupaFem.Blusa[2].SContorno=1;
	RoupaFem.Calca[2].SContorno=1;

	RoupaMasc.Blusa[2].SContorno=1;
	RoupaMasc.Calca[2].SContorno=1;
	
	SetaCor(&C111,1,1,1);//Cor Branca
	SetaCor(&C000,0,0,0);//Cor Negra
	SetaCor(&C001,0,0,1);//Cor Azul

	ColoreGrupo2V(Mulher.Bracos,Cores.Pele,4);//Colore Grupo Morfologico
	ColoreGrupo2V(Mulher.Pernas,Cores.Pele,10);
	ColoreGrupo2V(Mulher.Pes,Cores.Pele,8);
	ColoreGrupo2V(Mulher.Tronco,Cores.Pele,5);
	ColoreGrupo2V(Mulher.Bacia, Cores.Pele,2);
	ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);

	ColoreGrupo2V(Homem.Bracos,Cores.Pele,4);
	ColoreGrupo2V(Homem.Pernas,Cores.Pele,10);
	ColoreGrupo2V(Homem.Pes,Cores.Pele,8);
	ColoreGrupo2V(Homem.Tronco,Cores.Pele,5);
	ColoreGrupo2V(Homem.Bacia, Cores.Pele,2);
	ColoreGrupo2V(Homem.Peitoral,Cores.Pele,6);

	ColoreGrupo2V(Mulher.Cabeca,Cores.Pele,5);
	ColoreGrupo2V(CabeloFem.Cabelot,Cores.Cabelo,3);
	ColoreGrupo2V(CabeloFem.Cabelof,Cores.Cabelo,5);
	ColoreGrupo2V(CabeloFem.Sobrancelhas,C000,2);
	ColoreGrupo2V(Mulher.Boca,MisturaCor(Cores.Pele,Cores.Batom,0.3),9);//Mistura o Batom com a cor da pele
	Colore2V(&Mulher.Boca[8],MisturaCor(MisturaCor(Cores.Pele,Cores.Batom,0.3),C111,0.3));//Da o reflexo da boca

	ColoreGrupo2V(Homem.Cabeca,Cores.Pele,5);
	ColoreGrupo2V(CabeloMasc.Cabelot,Cores.Cabelo,3);
	ColoreGrupo2V(CabeloMasc.Cabelof,Cores.Cabelo,5);
	ColoreGrupo2V(CabeloMasc.Sobrancelhas,C000,2);

	ColoreGrupo2V(RoupaFem.Blusa,C111,3);
	ColoreGrupo2V(RoupaFem.Calca,C001,3);

	ColoreGrupo2V(RoupaMasc.Blusa,C111,3);
	ColoreGrupo2V(RoupaMasc.Calca,C001,3);

	Colore2V(&Mulher.Olhos[0],C111);
	Colore2V(&Mulher.Olhos[1],C111);
	Colore2V(&Mulher.Olhos[8],Cores.Iris);
	Colore2V(&Mulher.Olhos[9],Cores.Iris);
	Colore2V(&Mulher.Olhos[12],MisturaCor(Cores.Iris,C111,0.4));
	Colore2V(&Mulher.Olhos[13],MisturaCor(Cores.Iris,C111,0.4));

	Colore2V(&Homem.Olhos[0],C111);
	Colore2V(&Homem.Olhos[1],C111);
	Colore2V(&Homem.Olhos[2],Cores.Iris);
	Colore2V(&Homem.Olhos[4],Cores.Iris);
	Colore2V(&Homem.Olhos[7],MisturaCor(Cores.Iris,C111,0.4));
	Colore2V(&Homem.Olhos[8],MisturaCor(Cores.Iris,C111,0.4));

	Colore3V(&Mulher.Nariz[5],Cores.Pele);

	Colore3V(&Homem.Nariz[5],Cores.Pele);

	Associa2V(Mulher.Bracos, 4,Morfo.Musculos.Valor,Morfo.Gordura.Valor);//Associa as caracteristicas aos grupos morfologicos correspondentes
	Associa2V(Mulher.Pernas,10,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Mulher.Pes, 8,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Mulher.Tronco, 5,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Mulher.Bacia , 2,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa3V(Mulher.Peitos, 6,Morfo.TamPeitos.Valor,Morfo.Musculos.Valor,Morfo.Gordura.Valor);

	Associa2V(Homem.Bracos, 4,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Homem.Pernas,10,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Homem.Pes, 8,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Homem.Tronco, 5,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Homem.Bacia , 2,Morfo.Musculos.Valor,Morfo.Gordura.Valor);
	Associa2V(Homem.Peitoral, 6,Morfo.Musculos.Valor,Morfo.Gordura.Valor);


	Associa2V(CabeloFem.Cabelot, 3, Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
	Associa2V(CabeloFem.Cabelof, 5, Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
	Associa2V(Mulher.Cabeca, 5, Morfo.Queixo.Valor,   Morfo.Gordura.Valor);
	Associa2V(Mulher.Boca,   9, Morfo.TamBoca.Valor,  Morfo.LarBoca.Valor);
	Associa3V(Mulher.Nariz,  6, Morfo.TamNariz.Valor, Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
	Associa2V(Mulher.Olhos, 14, Morfo.TamOlhos.Valor, Morfo.IncOlhos.Valor);
	Associa2V(CabeloFem.Sobrancelhas, 2, 0, 0);

	Associa2V(CabeloMasc.Cabelot, 3, Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
	Associa2V(CabeloMasc.Cabelof, 5, Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
	Associa2V(Homem.Cabeca, 5, Morfo.Queixo.Valor,    Morfo.Gordura.Valor);
	Associa2V(Homem.Boca,   3, Morfo.TamBoca.Valor,   Morfo.LarBoca.Valor);
	Associa3V(Homem.Nariz,  6, Morfo.TamNariz.Valor,  Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
	Associa2V(Homem.Olhos, 12, Morfo.TamOlhos.Valor,  Morfo.IncOlhos.Valor);
	Associa2V(CabeloMasc.Sobrancelhas, 2, 0, 0);

	Associa2V(RoupaFem.Blusa, 3, Morfo.Musculos.Valor, Morfo.Gordura.Valor);
	Associa2V(RoupaFem.Calca, 4, Morfo.Musculos.Valor, Morfo.Gordura.Valor);

	Associa2V(RoupaMasc.Blusa, 3, Morfo.Musculos.Valor, Morfo.Gordura.Valor);
	Associa2V(RoupaMasc.Calca, 4, Morfo.Musculos.Valor, Morfo.Gordura.Valor);

	strcpy(Grupo,"Fisico");									//Inicia a aba do programa Fisico

	glClearColor(0, 0, 0, 1.0f);
}

void Desenha(void){
	int i=0;
	int Qual;					//Qualidade de exibicao do arquivo
	float g_face;                  //auxiliar desproporcao da face 
	float MDeslCab=Zoom.Corpo*(2.227);			//distanciamento do corpo para a cabeca da Mulher
	float HDeslCab=Zoom.Corpo*(2.744);			//distanciamento do corpo para a cabeca do Homem
	
    glMatrixMode(GL_MODELVIEW);

	glLoadIdentity(); // Limpa a janela de visualizacao com a cor de fundo especificada

	glClear(GL_COLOR_BUFFER_BIT);

	Cenario();									//Desenha o fundo
	
	Orelha( 20,420,"Fisico",Grupo);				//Telas de opcoes
	Orelha(109,420,"Face",Grupo);
	Orelha(188,420,"Cabelos",Grupo);
    Orelha(290,420,"Roupas",Grupo);
	Orelha(382,420,"Cores",Grupo);
	Orelha(460,420,"Corpo-Virtual",Grupo);
	
	//O desenho deve ser destrinchado na aba corpos virtuais
    Qual=1;
	
	//Matrix de transformacoes para centralizacao do desenho
	glPushMatrix();
	glTranslatef(320,65,0); 

	if(!Morfo.Sexo){//Mulher ou Homem
		//Mulher
		glPushMatrix();
		glTranslatef(0,MDeslCab,0);
		glScalef(Zoom.Face,Zoom.Face,1);
			if(!Morfo.Careca)DesenhaGrupo2V(Qual,CabeloFem.Cabelot, 3);//Cabelo atraz
		glPopMatrix();
		
		glPushMatrix();    
		glScalef(Zoom.Corpo,Zoom.Corpo,    1);
			DesenhaGrupo2V(Qual,Mulher.Bracos,	4);	//Desenho das partes do corpo
			DesenhaGrupo2V(Qual,Mulher.Pernas, 10);
			DesenhaGrupo2V(Qual,Mulher.Pes,		8);
			DesenhaGrupo2V(Qual,Mulher.Tronco,	5);
			DesenhaGrupo2V(Qual,Mulher.Bacia ,	2);
			if(!Morfo.Pelado) DesenhaGrupo2V(Qual,RoupaFem.Calca,	4);
			if(!Morfo.Pelado) DesenhaGrupo2V(Qual,RoupaFem.Blusa,	3);
			DesenhaGrupo3V(Qual,Mulher.Peitos,	6);
		glPopMatrix();

		glPushMatrix();
		glTranslatef(0,MDeslCab,0);
		glScalef(Zoom.Face,Zoom.Face,1);
			DesenhaGrupo2V(Qual,Mulher.Cabeca, 5);
			DesenhaGrupo2V(Qual,Mulher.Boca,   9);
			DesenhaGrupo3V(Qual,Mulher.Nariz,   6);
			DesenhaGrupo2V(Qual,Mulher.Olhos, 14);
			DesenhaGrupo2V(Qual,CabeloFem.Sobrancelhas,2);
			if(!Morfo.Careca)DesenhaGrupo2V(Qual,CabeloFem.Cabelof, 5);
		glPopMatrix();

	}else{
		glPushMatrix();
		glTranslatef(0,HDeslCab,0);
		glScalef(Zoom.Face,Zoom.Face,1);
			if(!Morfo.Careca)DesenhaGrupo2V(Qual,CabeloMasc.Cabelot, 3);
		glPopMatrix();
		
		glPushMatrix();
		glScalef(Zoom.Corpo,Zoom.Corpo,1);
			DesenhaGrupo2V(Qual,Homem.Bracos, 4);	//Desenho das partes do corpo
			DesenhaGrupo2V(Qual,Homem.Pernas,10);
			DesenhaGrupo2V(Qual,Homem.Pes,8);
			DesenhaGrupo2V(Qual,Homem.Tronco, 5);
			DesenhaGrupo2V(Qual,Homem.Bacia , 2);
			DesenhaGrupo2V(Qual,Homem.Peitoral, 6);
			if(!Morfo.Pelado)DesenhaGrupo2V(Qual,RoupaMasc.Calca,4);
			if(!Morfo.Pelado)DesenhaGrupo2V(Qual,RoupaMasc.Blusa,3);
		glPopMatrix();

		glPushMatrix();
		glTranslatef(0,HDeslCab,0);
		glScalef(Zoom.Face,Zoom.Face,1);
			DesenhaGrupo2V(Qual,Homem.Cabeca, 5);
			DesenhaGrupo2V(Qual,Homem.Boca, 3);
			DesenhaGrupo3V(Qual,Homem.Nariz,   6);
			DesenhaGrupo2V(Qual,Homem.Olhos, 12);
			DesenhaGrupo2V(Qual,CabeloMasc.Sobrancelhas,2);
			if(!Morfo.Careca)DesenhaGrupo2V(Qual,CabeloMasc.Cabelof, 5);
		glPopMatrix();
	}
	glPopMatrix();

	if(!strcmp(Grupo,"Fisico")){//tela fisico
		float g_tronco, g_pernas, m_tronco, m_pernas;//auxiliares desproporcao tronco e pernas
		
		g_face=(Morfo.Gordura.Valor+Morfo.GordFace.Valor)/2;

		g_tronco=(Morfo.Gordura.Valor  + Morfo.GordTronco.Valor)/2;
		m_tronco=(Morfo.Musculos.Valor + Morfo.MuscTronco.Valor)/2;

		g_pernas=(Morfo.Gordura.Valor  + Morfo.GordPernas.Valor)/2;
		m_pernas=(Morfo.Musculos.Valor + Morfo.MuscPernas.Valor)/2;

		Proporcao(Morfo.Altura.Valor,&Zoom.Corpo,&Zoom.Face);
		
		{
			Associa2V(Mulher.Bracos, 4,m_tronco,g_tronco);
			Associa2V(Mulher.Pernas,10,m_pernas,g_pernas);
			Associa2V(Mulher.Pes    ,8,m_pernas,g_pernas);
			Associa2V(Mulher.Tronco, 5,m_tronco,g_tronco);
			Associa2V(Mulher.Bacia , 2,m_pernas,g_pernas);
			Associa3V(Mulher.Peitos, 6,Morfo.TamPeitos.Valor,m_tronco,g_tronco);
			Associa2V(RoupaFem.Blusa,  3,m_tronco,g_tronco);
			Associa2V(RoupaFem.Calca,  4,m_pernas,g_pernas);


			Associa2V(Mulher.Cabeca, 5, Morfo.Queixo.Valor, g_face);
		}{
			Associa2V(Homem.Bracos, 4,m_tronco,g_tronco);
			Associa2V(Homem.Pernas,10,m_pernas,g_pernas);
			Associa2V(Homem.Pes    ,8,m_pernas,g_pernas);
			Associa2V(Homem.Tronco, 5,m_tronco,g_tronco);
			Associa2V(Homem.Bacia , 2,m_pernas,g_pernas);
			Associa2V(Homem.Peitoral, 6,m_tronco,g_tronco);
			Associa2V(RoupaMasc.Blusa,  3,m_tronco,g_tronco);
			Associa2V(RoupaMasc.Calca,  4,m_pernas,g_pernas);

			Associa2V(Homem.Cabeca, 5, Morfo.Queixo.Valor, g_face);
		}

		Seletor(100,275,&Morfo.Sexo,"Sexo");

		Morfo.Altura.Valor     = Barra( 45 ,200,&Morfo.Altura.Desloc,  "Altura");
		Morfo.TamPeitos.Valor  = Barra(100 ,100,&Morfo.TamPeitos.Desloc,"Seios");

		Morfo.Musculos.Valor   = Barra(440,350,&Morfo.Musculos.Desloc,"Musculos");
		Morfo.MuscTronco.Valor = Barra(480,300,&Morfo.MuscTronco.Desloc, "M-Tronco");
		Morfo.MuscPernas.Valor = Barra(480,250,&Morfo.MuscPernas.Desloc, "M-Pernas");
		
		Morfo.Gordura.Valor    = Barra(440,150,&Morfo.Gordura.Desloc, "Gordura");
		Morfo.GordTronco.Valor = Barra(480,100,&Morfo.GordTronco.Desloc, "G-Tronco");
		Morfo.GordPernas.Valor = Barra(480, 50,&Morfo.GordPernas.Desloc, "G-Pernas");
	}

	if(!strcmp(Grupo,"Face")){//tela fisico

		g_face=(Morfo.Gordura.Valor+Morfo.GordFace.Valor)/2;
		
		{
			Associa2V(Mulher.Cabeca, 5, Morfo.Queixo.Valor, g_face);
			Associa2V(Mulher.Boca,   9, Morfo.TamBoca.Valor, Morfo.LarBoca.Valor);
			Associa3V(Mulher.Nariz,  6, Morfo.TamNariz.Valor, Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
			Associa2V(Mulher.Olhos, 14, Morfo.TamOlhos.Valor, Morfo.IncOlhos.Valor);
		}{
			Associa2V(Homem.Cabeca, 5, Morfo.Queixo.Valor, g_face);
			Associa2V(Homem.Boca,   3, Morfo.TamBoca.Valor, Morfo.LarBoca.Valor);
			Associa3V(Homem.Nariz,  6, Morfo.TamNariz.Valor, Morfo.LarNariz.Valor, Morfo.IncNariz.Valor);
			Associa2V(Homem.Olhos, 12, Morfo.TamOlhos.Valor, Morfo.IncOlhos.Valor);
		}

		Morfo.Queixo.Valor   = Barra(60 ,300,&Morfo.Queixo.Desloc,  "Queixo");
		Morfo.GordFace.Valor = Barra(100,250,&Morfo.GordFace.Desloc,  "Gordura");
		Morfo.TamBoca.Valor  = Barra(60,150,&Morfo.TamBoca.Desloc, "Boca");
		Morfo.LarBoca.Valor  = Barra(100,100,&Morfo.LarBoca.Desloc,"Largura");
		Morfo.TamOlhos.Valor = Barra(440,300,&Morfo.TamOlhos.Desloc,"Olhos");
		Morfo.IncOlhos.Valor = Barra(480,250,&Morfo.IncOlhos.Desloc,"Inclinacao");
		Morfo.TamNariz.Valor = Barra(440,175,&Morfo.TamNariz.Desloc,"Nariz");
		Morfo.LarNariz.Valor = Barra(480,125,&Morfo.LarNariz.Desloc,"Largura");
		Morfo.IncNariz.Valor = Barra(480,75, &Morfo.IncNariz.Desloc,"Inclinacao");
	}

	if(!strcmp(Grupo,"Cabelos")){
		{
			Associa2V(CabeloFem.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloFem.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}{
			Associa2V(CabeloMasc.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloMasc.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}

		Morfo.TamCabelo.Valor = Barra(40,  250, &Morfo.TamCabelo.Desloc, "Cabelo");
		Morfo.OndCabelo.Valor = Barra(80, 200, &Morfo.OndCabelo.Desloc, "Ondulacao");
        Seletor(480,220,&Morfo.Careca,"Careca");
	}

	if(!strcmp(Grupo,"Roupas")){
        Seletor(100,275,&Morfo.Pelado,"Pelado(a)");
        if (!Morfo.Pelado) ColoreGrupo3V(Mulher.Peitos,C111,6);
        else ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);
	}

	if(!strcmp(Grupo,"Cores")){
		struct Cor CAux;
		SetaCor(&CAux,1,1,1);//Cor Branca

		CorZero();//Gerencia o caso de todas as cores serem 0

		TabCor(20,100,"Pele",&Cores.Pele,P.Pele);
		TabCor(420,250,"Olhos",&Cores.Iris,P.Iris);
		TabCor(420,100,"Cabelos",&Cores.Cabelo,P.Cabelo);
		
		{
			ColoreGrupo2V(Mulher.Bracos,Cores.Pele,4);
			ColoreGrupo2V(Mulher.Pernas,Cores.Pele,10);
			ColoreGrupo2V(Mulher.Pes,Cores.Pele,8);
			ColoreGrupo2V(Mulher.Tronco,Cores.Pele,5);
			ColoreGrupo2V(Mulher.Bacia, Cores.Pele,2);
			if (!Morfo.Pelado) ColoreGrupo3V(Mulher.Peitos,C111,6);
            else ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);
			ColoreGrupo2V(Mulher.Cabeca,Cores.Pele,5);
			Colore3V(&Mulher.Nariz[5],Cores.Pele);
			ColoreGrupo2V(Mulher.Boca,MisturaCor(Cores.Pele,Cores.Batom,0.3),9);//Mistura o Batom com a cor da pele
			Colore2V(&Mulher.Boca[8],MisturaCor(MisturaCor(Cores.Pele,Cores.Batom,0.3),CAux,0.3));//Da o reflexo da boca

			ColoreGrupo2V(CabeloFem.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloFem.Cabelof,Cores.Cabelo,5);

			Colore2V(&Mulher.Olhos[8],Cores.Iris);
			Colore2V(&Mulher.Olhos[9],Cores.Iris);
			Colore2V(&Mulher.Olhos[12],MisturaCor(Cores.Iris,CAux,0.4));
			Colore2V(&Mulher.Olhos[13],MisturaCor(Cores.Iris,CAux,0.4));
		}{
			ColoreGrupo2V(Homem.Bracos,Cores.Pele,4);
			ColoreGrupo2V(Homem.Pernas,Cores.Pele,10);
			ColoreGrupo2V(Homem.Pes,Cores.Pele,8);
			ColoreGrupo2V(Homem.Tronco,Cores.Pele,5);
			ColoreGrupo2V(Homem.Bacia, Cores.Pele,2); 
			ColoreGrupo2V(Homem.Peitoral,Cores.Pele,6);

			ColoreGrupo2V(Homem.Cabeca,Cores.Pele,5);
			Colore3V(&Homem.Nariz[5],Cores.Pele);

			ColoreGrupo2V(CabeloMasc.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloMasc.Cabelof,Cores.Cabelo,5);

			Colore2V(&Homem.Olhos[2],Cores.Iris);
			Colore2V(&Homem.Olhos[4],Cores.Iris);
			Colore2V(&Homem.Olhos[7],MisturaCor(Cores.Iris,CAux,0.4));
			Colore2V(&Homem.Olhos[8],MisturaCor(Cores.Iris,CAux,0.4));
		}
	}

	if(!strcmp(Grupo,"Corpo-Virtual")){
		if(!strcmp(Funcao,"")){
			Botao(90,300,"Abrir",Funcao);
			Botao(50,200,"Salvar",Funcao);
		}else{
			Arquivo(Funcao);
		}
	}

	glutSwapBuffers();// Executa os comandos OpenGL
}


int main(int argc, char **argv){
	glutInit(&argc, argv);
	Janela.Max_x=640;
	Janela.Max_y=480;
	Janela.x=Janela.Max_x;
	Janela.y=Janela.Max_y;
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(Janela.x,Janela.y);
    glutInitWindowPosition(10,10);
    glutCreateWindow("Sistema de Corpos Virtuais");
    glutDisplayFunc(Desenha);
    glutReshapeFunc(AlteraTamanhoJanela);
	glutMotionFunc(MoveMouseBotaoPressionado);
	glutPassiveMotionFunc(MoveMouse);
	glutMouseFunc(GerenciaMouse);
	glutSpecialFunc(TeclasEspeciais); 
	glutKeyboardFunc(GerenciaTeclado);
    Inicializa();
    glutMainLoop();
	return 1;
}
