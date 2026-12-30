#include <stdlib.h>
#include <GL/glut.h>
#include <stdio.h>
#include <string.h>	

#include "Drawing/Color.h"
#include "Drawing/Scenery.h"

#include "Auxiliary/AuxStr.h"
#include "Auxiliary/AuxDraw.h"
#include "Auxiliary/AuxOpenGl.h"

#include "Input/MouseManager.h"

#include "Components/Button.h"
#include "Components/TextField.h"
#include "Components/TabsSelector.h"

#include "Customization/AvatarCustomizer.h"
#include "Customization/SkinColorInterpolator.h"
#include "Customization/HairColorInterpolator.h"
#include "Customization/EyesColorInterpolator.h"

#include "Files/AuxOldColors.h"

#ifndef CALLBACK 
#define CALLBACK
#endif

//---------------Estruturas e Variaveis-------------------------//

MouseManager _mouseManager = MouseManager();

TabsSelector _tabsSelector = TabsSelector();

TextField _nameTextField = TextField(430, 350);

int Lista;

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

const float DEFAULT_OUTLINE_WIDTH = 2.0f;

struct Des2V{ //Tipo para desenhos com 2 variaveis
	Color C; //Cor
	int Fechado;
	float OutlineWidth = DEFAULT_OUTLINE_WIDTH;
	Color OutlineColor;
	float V1,V2;								//Variacao da 1 e 2 variavel
	struct Arm2V D;									//Desenhos,(9)
};

struct Des3V{									//Tipo para desenhos com 3 variaveis
	Color C;										//Cor
	int Fechado;
	float OutlineWidth = DEFAULT_OUTLINE_WIDTH;
	Color OutlineColor;
	float V1,V2,V3;								//Variacao da 1, 2 e 3 variaves
	struct Arm3V D;									//Desenhos,(27)
};

struct Caracteristica{							//Valor da caracteristica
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

struct Morfo{				//Caracteristicas Morfologicas do corpo
	float Gender;
	float Careca;
    float Pelado;
	float SkinMelanin;
	float SkinHue;
	float EyesMelanin;
	float EyesHue;
	float HairMelanin;
	float HairHue;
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

std::map<std::list<std::string>, float*>
	_avatarValues =
	{
		{ { "BodyShape", "Gender" }, &Morfo.Gender },
		{ { "BodyShape", "Height" }, &Morfo.Altura.Valor },
		{ { "BodyShape", "Breasts" }, &Morfo.TamPeitos.Valor },
		{ { "Muscles", "Overall" }, &Morfo.Musculos.Valor },
		{ { "Muscles", "Trunk" }, &Morfo.MuscTronco.Valor },
		{ { "Muscles", "Legs" }, &Morfo.MuscPernas.Valor },
		{ { "Fat", "Overall" }, &Morfo.Gordura.Valor },
		{ { "Fat", "Trunk" }, &Morfo.GordTronco.Valor },
		{ { "Fat", "Legs" }, &Morfo.GordPernas.Valor },
		{ { "FaceShape", "Chin" }, &Morfo.Queixo.Valor },
		{ { "Fat", "Face" }, &Morfo.GordFace.Valor },
		{ { "Mouth", "Size" }, &Morfo.TamBoca.Valor },
		{ { "Mouth", "Width" }, &Morfo.LarBoca.Valor },
		{ { "Eyes", "Size" }, &Morfo.TamOlhos.Valor },
		{ { "Eyes", "Inclination" }, &Morfo.IncOlhos.Valor },
		{ { "Nose", "Size" }, &Morfo.TamNariz.Valor },
		{ { "Nose", "Width" }, &Morfo.LarNariz.Valor },
		{ { "Nose", "Inclination" }, &Morfo.IncNariz.Valor },
		{ { "HairShape", "Size" }, &Morfo.TamCabelo.Valor },
		{ { "HairShape", "Curlyness" }, &Morfo.OndCabelo.Valor },
		{ { "HairShape", "Baldness" }, &Morfo.Careca },
		{ { "Clothes", "Nakedness" }, &Morfo.Pelado },
		{ { "SkinColor", "Melanin" }, &Morfo.SkinMelanin },
		{ { "SkinColor", "Hue" }, &Morfo.SkinHue },
		{ { "EyeColor", "Melanin" }, &Morfo.EyesMelanin },
		{ { "EyeColor", "Hue" }, &Morfo.EyesHue },
		{ { "HairColor", "Melanin" }, &Morfo.HairMelanin },
		{ { "HairColor", "Hue" }, &Morfo.HairHue }
	};

AvatarCustomizer _avatarCustomizer =
	AvatarCustomizer(_avatarValues);

struct Cores{										//Cores das partes do corpo
	Color Pele;
	Color Batom;
	Color Cabelo;
	Color Iris;
}Cores;

SkinColorInterpolator _skinColorInterpolator =
	SkinColorInterpolator();

HairColorInterpolator _hairColorInterpolator =
	HairColorInterpolator();

EyesColorInterpolator _eyesColorInterpolator =
	EyesColorInterpolator();

struct Janela{										//Variaveis da Janela										
	int Max_x;
	int Max_y;
	int x;
	int y;	
}Janela;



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

void DrawOutline(
	GLenum mode, int start, int end,
	float width, Color color
)
{
	bool isOutlined = width > 0.0f;

	if (isOutlined)
	{
		glLineWidth(width);

		color.Activate();

		glBegin(mode);

		for (int i = start; i <= end; i++)
		{
			double x = M[i][0];
			double y = M[i][1];

			glVertex2d(x, y);
		}

		glEnd();
	}
}

void DesPolig2V(int Qual, struct Des2V Pol){
	int i,I,S;
	I=Pol.D.Aux.Inf;
	S=Pol.D.Aux.Sup;

	float width = Pol.OutlineWidth;

	Color color = Pol.OutlineColor;

	if(!Pol.Fechado){
		DrawOutline(GL_LINE_STRIP, I, S, width, color);
	}
	else{
		//Desenha o Poligono
		Pol.C.Activate();
		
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

		DrawOutline(GL_LINE_LOOP, I, S, width, color);
	}
}

void DesPolig3V(int Qual, struct Des3V Pol)
{
	int i,I,S;
	I=Pol.D.Aux.Inf;
	S=Pol.D.Aux.Sup;

	float width = Pol.OutlineWidth;

	Color color = Pol.OutlineColor;

	if(!Pol.Fechado)
	{
		DrawOutline(GL_LINE_STRIP, I, S, width, color);
	}
	else
	{
		Pol.C.Activate();
			glBegin(GL_POLYGON);//Desenha o Poligono
				for(i=I;i<=S;i++)
					glVertex2f((M[i][0]),(M[i][1]));
			glEnd();

		DrawOutline(GL_LINE_LOOP, I, S, width, color);
	}
}

//FindAgain

void UpdateColors()
{
	Cores.Pele =
		_skinColorInterpolator.GetColor(
			Morfo.SkinMelanin, Morfo.SkinHue
		);

	Cores.Iris =
		_eyesColorInterpolator.GetColor(
			Morfo.EyesMelanin, Morfo.EyesHue
		);

	Cores.Cabelo =
		_hairColorInterpolator.GetColor(
			Morfo.HairMelanin, Morfo.HairHue
		);
}

void CreateAndRunButton(
	int x, int y, const char *buttonName, char *actionName
)
{
	Button button = Button(x, y, buttonName);

	button.Draw();

	bool isClicked = button.GetIsClicked(_mouseManager);

	if (isClicked)
	{
		strcpy(actionName, buttonName);
	}
}

//Salva as configuracoes do usuario
//The values at 0 are not saved

void SaveValue(FILE *file, const char *tag, float value)
{
	bool isNotZero = value != 0.0f;

	if (isNotZero)
	{
		fprintf(file, "\n<%s>%f</%s>", tag, value, tag);
	}
}

void Salvar(const char* Nome, char* s){
	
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

		fputs("\n<cv version=\"0.2\">", arq);

		float gender = -1.0f;

		bool isMan = Morfo.Gender > 0.0f;

		if (isMan)
		{
			gender = 1.0f;
		}

		SaveValue(arq, "gender", gender);
		
		if(Morfo.Altura.Valor){
			fputs("\n<altura>",arq);
			sprintf(Limpo,"%f",Morfo.Altura.Valor);
			fputs(Limpo,arq);
			fputs("</altura>",arq);
		}
		
		if((Morfo.TamPeitos.Valor)&&(!Morfo.Gender)){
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

		bool isSkinChanged =
			Morfo.SkinMelanin || Morfo.SkinHue;

		if (isSkinChanged)
		{
			fputs("\n<pele>", arq);

			SaveValue(arq, "melanin", Morfo.SkinMelanin);
			SaveValue(arq, "hue", Morfo.SkinHue);

			fputs("</pele>", arq);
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
		
		bool isEyesChanged =
			Morfo.TamOlhos.Valor || Morfo.IncOlhos.Valor ||
			Morfo.EyesMelanin || Morfo.EyesHue;

		if (isEyesChanged)
		{
			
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
			
			SaveValue(arq, "melanin", Morfo.EyesMelanin);
			SaveValue(arq, "hue", Morfo.EyesHue);

			fputs("</olhos>",arq);
		}
		
		bool isHairChanged =
			Morfo.TamCabelo.Valor || Morfo.OndCabelo.Valor ||
			Morfo.HairMelanin || Morfo.HairHue;

		if (isHairChanged)
		{
			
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

			SaveValue(arq, "melanin", Morfo.HairMelanin);
			SaveValue(arq, "hue", Morfo.HairHue);

			fputs("</cabelos>",arq);
		}

		fputs("\n</cv>",arq);
		fclose(arq);
		strcpy(s,"");
	}
};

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

void TeclasEspeciais(int key, int x, int y){

}

void GerenciaTeclado(unsigned char key, int x, int y)
{
	bool isVirtualBodyTab =
		_tabsSelector.GetIsCurrent("Corpo-Virtual");

	if (isVirtualBodyTab)
	{
		_nameTextField.UpdateText(key);
	}

	glutPostRedisplay();
}

void Abrir(const char* Nome, char* s);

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
		_nameTextField.Draw();

		CreateAndRunButton(x,y+60,"Abrir",Funcao);
		CreateAndRunButton(x,y-10,"Cancela",Funcao);

		bool isOpenClicked =
			strcmp(Funcao, "Abrir") == 0;

		if (isOpenClicked)
		{
			std::string name = _nameTextField.GetText();

			const char* nameText = name.c_str();

			Abrir(nameText, s);
		}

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
		_nameTextField.Draw();

		CreateAndRunButton(x,y+60,"Salvar",Funcao);
		CreateAndRunButton(x,y-10,"Cancela",Funcao);

		bool isSaveClicked =
			strcmp(Funcao, "Salvar") == 0;

		if (isSaveClicked)
		{
			std::string name = _nameTextField.GetText();

			const char* nameText = name.c_str();

			Salvar(nameText, s);
		}

		if(!strcmp(Funcao,"Cancela")) strcpy(s,"");
	}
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

void Importa3V(struct Des3V Lista[], const char *nome)
{
	//seletor de sinalizador
	int i;
	//Contador de vertices do poligono
	int j;
	//Ajuste para QT de Algarismos
	int casas;											
	//figura corrente
	int figura;
	//numero do arquivo corrente
	int nArq=0,nV1,nV2,nV3;
	//Tipo de vertice atual e anterior
	int TVert,TVertAnt;									

	//sinalizadores: no, intercecao,
	//	novo poligono, curva fechada 0,1,2,3
	static const char *simbo[]=
	{
		"		*SHAPE_VERTEX_KNOT",""
		"		*SHAPE_VERTEX_INTE",
		"		*SHAPE_VERTEXCOUNT",
		"		*SHAPE_CLOSED\n"
	};
	
	//Finalizadores p/ arquivos 3V
	static const char *fim[]=
	{
		"-1-1-1.ASE","0-1-1.ASE","1-1-1.ASE",
	   "-10-1.ASE", "00-1.ASE", "10-1.ASE",
	   "-11-1.ASE", "01-1.ASE", "11-1.ASE",
	   
	   "-1-10.ASE","0-10.ASE","1-10.ASE",
	   "-100.ASE", "000.ASE", "100.ASE",
	   "-110.ASE", "010.ASE", "110.ASE",

	   "-1-11.ASE","0-11.ASE","1-11.ASE",
	   "-101.ASE", "001.ASE", "101.ASE",
	   "-111.ASE", "011.ASE", "111.ASE"
	};
	
	//Auxiliares p/ leitura do arquivo
	FILE *arq;												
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
		
		//Primeira e segunda e terceira vaiaveis
		nV3=nArq/9;						
		nV2=(nArq-(nV3*9))/3;														
		nV1=(nArq-(nV3*9))-(nV2*3);

		while(!(feof(arq))){
		  	fgets(s,21,arq);
			for(i=0;i<4;i++)
				if(!strcmp(s,simbo[i]))
				{
					if(i==2)
					{											//Comando mudanca de poligono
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
					}
					else 
						if(i==3)
						{										//Comando de poligono fechado
							if(nArq==0) Lista[figura+1].Fechado=1;		//A figura que vira e fechada
						}
						else
						{
							if(i==0) fgets(s2,4+casas,arq);				//limpa espaco entre as variaveis
							if(i==1) fgets(s2,6+casas,arq);
							
							//Captura x
							fgets(s,8,arq);		
							
							if(s[0]=='-')
							{								//Ajusta caso negativo
								fgets(s2,2,arq);
								strcat(s,s2);
							}
							fgets(s2,9,arq);							//Captura y
							if(s2[1]=='-')
							{								//Ajusta caso negativo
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

void MoveMouseBotaoPressionado(int x, int y)
{
	// mouse.x_ant=mouse.x;
	// mouse.y_ant=mouse.y;
	// mouse.x=x;
	// mouse.y=(Janela.y-y);
	
	int inverse_y = Janela.y-y;
	
	_mouseManager.UpdatePosition(x, inverse_y);
	
	glutPostRedisplay();
}

void MoveMouse(int x,int y)
{
	// mouse.x_ant=mouse.x;
	// mouse.y_ant=mouse.y;
	// mouse.x=x;
	// mouse.y=(Janela.y-y);
	
	int inverse_y = Janela.y-y;
	
	_mouseManager.UpdatePosition(x, inverse_y);
	
	glutPostRedisplay();
}

void GerenciaMouse(int button, int state, int x, int y)
{		
	bool isLeftButton = button == GLUT_LEFT_BUTTON;
	
    if (isLeftButton)
    {
    	bool isDown = state == GLUT_DOWN;
    	
    	_mouseManager.SetIsLeftClicked(isDown);
    }
         
	glutPostRedisplay();
}

void AlteraTamanhoJanela(GLsizei L, GLsizei A)
{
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

void Colore2V(struct Des2V *Poligono,Color Preenchimento){
	(*Poligono).C=Preenchimento;
}

void Colore3V(struct Des3V *Poligono,Color Preenchimento){
	(*Poligono).C=Preenchimento;
}

void ColoreGrupo2V(struct Des2V Poligono[],Color Preenchimento,int Quant){
	int i;
	for(i=0;i<Quant;i++){
		Poligono[i].C=Preenchimento;
	}
}

void ColoreGrupo3V(struct Des3V Poligono[],Color Preenchimento,int Quant){
	int i;
	for(i=0;i<Quant;i++){
		Poligono[i].C=Preenchimento;
	}
}

void SetOutlineWidth(Des2V group[], int size, float width)
{
	for (int i = 0; i < size; i++)
	{
		group[i].OutlineWidth = width;
	}
}

void SetOutlineWidth(Des3V group[], int size, float width)
{
	for (int i = 0; i < size; i++)
	{
		group[i].OutlineWidth = width;
	}
}

void FillMouthColors()
{
	Color white = Color(1.0f, 1.0f, 1.0f);

	//The lipstick is blended with the color of the skin

	Color mouth =
		Color::BlendColors(
			0.3f, Cores.Pele, Cores.Batom
		);

	Color mouthShine =
		Color::BlendColors(0.3f, mouth, white);

	ColoreGrupo2V(Mulher.Boca, mouth, 9);

	Colore2V(&Mulher.Boca[8], mouthShine);
}

void FillIrisColors()
{
	Color iris = Cores.Iris;

	Color white = Color(1.0f, 1.0f, 1.0f);
	Color black = Color(0.0f, 0.0f, 0.0f);

	Color irisBlended =
		Color::BlendColors(0.4f, iris, white);

	Color irisOutline =
		Color::BlendColors(0.6f, iris, black);

	Colore2V(&Mulher.Olhos[8], iris);
	Colore2V(&Mulher.Olhos[9], iris);
	Colore2V(&Mulher.Olhos[12], irisBlended);
	Colore2V(&Mulher.Olhos[13], irisBlended);

	Mulher.Olhos[8].OutlineColor = irisOutline;
	Mulher.Olhos[9].OutlineColor = irisOutline;

	Colore2V(&Homem.Olhos[2], iris);
	Colore2V(&Homem.Olhos[4], iris);
	Colore2V(&Homem.Olhos[7], irisBlended);
	Colore2V(&Homem.Olhos[8], irisBlended);

	Homem.Olhos[2].OutlineColor = irisOutline;
	Homem.Olhos[4].OutlineColor = irisOutline;
}

//The files without a version are from 0.1

bool GetIsOldVersion(const char *text)
{
	const char *version = strstr(text, "<cv version=");

	return version == nullptr;
}

float ReadValue(char *text, const char *tag)
{
	char valueText[1000];

	AuxStr::Atributo(text, tag, valueText);

	double value = atof(valueText);

	return (float)value;
}

void ReadGenderAndColors(char *text)
{
	float gender = ReadValue(text, "gender");

	bool isMan = gender > 0.0f;

	Morfo.Gender = (float)isMan;

	char skin[1000];
	char eyes[1000];
	char hair[1000];

	AuxStr::Atributo(text, "pele", skin);
	AuxStr::Atributo(text, "olhos", eyes);
	AuxStr::Atributo(text, "cabelos", hair);

	Morfo.SkinMelanin = ReadValue(skin, "melanin");
	Morfo.SkinHue = ReadValue(skin, "hue");

	Morfo.EyesMelanin = ReadValue(eyes, "melanin");
	Morfo.EyesHue = ReadValue(eyes, "hue");

	Morfo.HairMelanin = ReadValue(hair, "melanin");
	Morfo.HairHue = ReadValue(hair, "hue");
}

void ReadOldGenderAndColors(char *text)
{
	char *attribute = strstr(text, "sexo");

	//The letter comes after sexo="

	char gender = attribute[6];

	bool isMan = gender != 'f';

	Morfo.Gender = (float)isMan;

	Color skin = AuxOldColors::GetSkinColor(text);
	Color eyes = AuxOldColors::GetEyesColor(text);
	Color hair = AuxOldColors::GetHairColor(text);

	std::vector<float> skinValues =
		_skinColorInterpolator.GetClosestValues(skin);

	Morfo.SkinMelanin = skinValues[0];
	Morfo.SkinHue = skinValues[1];

	std::vector<float> eyesValues =
		_eyesColorInterpolator.GetClosestValues(eyes);

	Morfo.EyesMelanin = eyesValues[0];
	Morfo.EyesHue = eyesValues[1];

	std::vector<float> hairValues =
		_hairColorInterpolator.GetClosestValues(hair);

	Morfo.HairMelanin = hairValues[0];
	Morfo.HairHue = hairValues[1];
}

void Abrir(const char* Nome, char* s){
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

		Arq_Ler(arq,texto);

		bool isOldVersion = GetIsOldVersion(texto);

		if (isOldVersion)
		{
			ReadOldGenderAndColors(texto);
		}
		else
		{
			ReadGenderAndColors(texto);
		}

		{//Altura
			AuxStr::Atributo(texto,"altura",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.Altura.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Seios
			AuxStr::Atributo(texto,"seios",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.TamPeitos.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculatura
			AuxStr::Atributo(texto,"musculos",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.Musculos.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculo tronco
			AuxStr::Atributo(texto,"musculos",aux1);
			AuxStr::Atributo(aux1,"tronco",aux2);
			Morfo.MuscTronco.Valor = atof(aux2);
			m_tronco=(Morfo.Musculos.Valor + Morfo.MuscTronco.Valor)/2;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Musculo Perna
			AuxStr::Atributo(texto,"musculos",aux1);
			AuxStr::Atributo(aux1,"pernas",aux2);
			Morfo.MuscPernas.Valor = atof(aux2);
			m_pernas=(Morfo.Musculos.Valor + Morfo.MuscPernas.Valor)/2;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura
			AuxStr::Atributo(texto,"gordura",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.Gordura.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Tronco
			AuxStr::Atributo(texto,"gordura",aux1);
			AuxStr::Atributo(aux1,"tronco",aux2);
			Morfo.GordTronco.Valor = atof(aux2);
			g_tronco=(Morfo.Gordura.Valor + Morfo.GordTronco.Valor)/2;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Pernas
			AuxStr::Atributo(texto,"gordura",aux1);
			AuxStr::Atributo(aux1,"pernas",aux2);
			Morfo.GordPernas.Valor = atof(aux2);
			g_pernas=(Morfo.Gordura.Valor + Morfo.GordPernas.Valor)/2;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Gordura Face
			AuxStr::Atributo(texto,"gordura",aux1);
			AuxStr::Atributo(aux1,"face",aux2);
			Morfo.GordFace.Valor = atof(aux2);
			g_face=(Morfo.Gordura.Valor + Morfo.GordFace.Valor)/2;
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Queixo
			AuxStr::Atributo(texto,"queixo",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.Queixo.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Boca
			AuxStr::Atributo(texto,"boca",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.TamBoca.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Boca
			AuxStr::Atributo(texto,"boca",aux1);
			AuxStr::Atributo(aux1,"largura",aux2);
			Morfo.LarBoca.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Olhos
			AuxStr::Atributo(texto,"olhos",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.TamOlhos.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Boca
			AuxStr::Atributo(texto,"olhos",aux1);
			AuxStr::Atributo(aux1,"inclinacao",aux2);
			Morfo.IncOlhos.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Nariz
			AuxStr::Atributo(texto,"nariz",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.TamNariz.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Largura Nariz
			AuxStr::Atributo(texto,"nariz",aux1);
			AuxStr::Atributo(aux1,"largura",aux2);
			Morfo.LarNariz.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Inclinacao Nariz
			AuxStr::Atributo(texto,"nariz",aux1);
			AuxStr::Atributo(aux1,"inclinacao",aux2);
			Morfo.IncNariz.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Tamanho Cabelos
			AuxStr::Atributo(texto,"cabelos",aux1);
			AuxStr::Valor(aux1,aux2);
			Morfo.TamCabelo.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		{//Ondulacao Cabelos
			AuxStr::Atributo(texto,"cabelos",aux1);
			AuxStr::Atributo(aux1,"ondulacao",aux2);
			Morfo.OndCabelo.Valor = atof(aux2);
			strcpy(aux1,"");
			strcpy(aux2,"");
		}
		//Associa Altura
		{
			Proporcao(Morfo.Altura.Valor,&Zoom.Corpo,&Zoom.Face);
		}
		// Associa Fisico
		{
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
		//Associa Face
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
		//Associa Cabelos
		{
			
			Associa2V(CabeloFem.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloFem.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}{
			Associa2V(CabeloMasc.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloMasc.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}
		//Colore
		{
			UpdateColors();

			ColoreGrupo2V(Mulher.Bracos,Cores.Pele,4);
			ColoreGrupo2V(Mulher.Pernas,Cores.Pele,10);
			ColoreGrupo2V(Mulher.Pes,Cores.Pele,8);
			ColoreGrupo2V(Mulher.Tronco,Cores.Pele,5);
			ColoreGrupo2V(Mulher.Bacia, Cores.Pele,2);
			ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);

			ColoreGrupo2V(Mulher.Cabeca,Cores.Pele,5);
			Colore3V(&Mulher.Nariz[5],Cores.Pele);

			FillMouthColors();

			ColoreGrupo2V(CabeloFem.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloFem.Cabelof,Cores.Cabelo,5);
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
		}

		FillIrisColors();

		std::vector<InterpolationCommand> commands =
			_avatarCustomizer.GetInterpolations();

		for (InterpolationCommand command : commands)
		{
			_tabsSelector.SetInterpolation(command);
		}

		fclose(arq);
		strcpy(s,"");
	}
}


Color C111 = Color(1.0f, 1.0f, 1.0f);//Cor Branca
Color C000 = Color(0.0f, 0.0f, 0.0f);//Cor Negra
Color C001 = Color(0.0f, 0.0f, 1.0f);//Cor Azul
 
void Inicializa (void){
	
	unsigned long int i=0;

	//glEnable(GL_LINE_STIPPLE);
	//glLineStipple(3,0xcccc);
	//glShadeModel(GL_FLAT);
	//glPointSize(1000.0);
	glLineWidth(DEFAULT_OUTLINE_WIDTH);

	Morfo.Gender=0;
    
    Morfo.Pelado=1;
    
	Cores.Batom = Color(1.0f, 0.0f, 0.0f);

	UpdateColors();
	
	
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

	for(i=0; i<topo; i++)
	{
		M[i][2]=0;
	}
	
	//The lines inside the face are thinner

	float earsWidth = 1.0f;
	float noseWidth = 1.5f;
	float mouthWidth = 1.5f;
	float eyelidsWidth = 1.5f;
	float irisWidth = 1.0f;

	SetOutlineWidth(Mulher.Cabeca, 2, earsWidth);
	SetOutlineWidth(Mulher.Nariz, 6, noseWidth);
	SetOutlineWidth(Mulher.Boca, 9, mouthWidth);
	SetOutlineWidth(Mulher.Olhos, 14, eyelidsWidth);

	Mulher.Olhos[8].OutlineWidth = irisWidth;
	Mulher.Olhos[9].OutlineWidth = irisWidth;

	SetOutlineWidth(Homem.Cabeca, 2, earsWidth);
	SetOutlineWidth(Homem.Nariz, 6, noseWidth);
	SetOutlineWidth(Homem.Boca, 3, mouthWidth);
	SetOutlineWidth(Homem.Olhos, 12, eyelidsWidth);

	Homem.Olhos[2].OutlineWidth = irisWidth;
	Homem.Olhos[4].OutlineWidth = irisWidth;

	//These polygons have no outline

	Mulher.Pernas[2].OutlineWidth = 0.0f;

	Mulher.Pes[2].OutlineWidth = 0.0f;
	Mulher.Pes[3].OutlineWidth = 0.0f;
	Mulher.Pes[6].OutlineWidth = 0.0f;
	Mulher.Pes[7].OutlineWidth = 0.0f;

	Mulher.Tronco[2].OutlineWidth = 0.0f;
	Mulher.Tronco[3].OutlineWidth = 0.0f;
	Mulher.Tronco[4].OutlineWidth = 0.0f;

	Mulher.Bacia[0].OutlineWidth = 0.0f;
	Mulher.Bacia[1].OutlineWidth = 0.0f;
		
	Mulher.Peitos[2].OutlineWidth = 0.0f;
	Mulher.Peitos[3].OutlineWidth = 0.0f;

	Homem.Pernas[9].OutlineWidth = 0.0f;

	Homem.Pes[2].OutlineWidth = 0.0f;
	Homem.Pes[3].OutlineWidth = 0.0f;
	Homem.Pes[6].OutlineWidth = 0.0f;
	Homem.Pes[7].OutlineWidth = 0.0f;

	Homem.Tronco[2].OutlineWidth = 0.0f;
	Homem.Tronco[3].OutlineWidth = 0.0f;
	Homem.Tronco[4].OutlineWidth = 0.0f;

	Homem.Bacia[0].OutlineWidth = 0.0f;
	Homem.Bacia[1].OutlineWidth = 0.0f;
		
	Homem.Peitoral[2].OutlineWidth = 0.0f;
	Homem.Peitoral[3].OutlineWidth = 0.0f;


	Mulher.Cabeca[4].OutlineWidth = 0.0f;

	Homem.Cabeca[4].OutlineWidth = 0.0f;

	CabeloFem.Sobrancelhas[0].OutlineWidth = 0.0f;
	CabeloFem.Sobrancelhas[1].OutlineWidth = 0.0f;

	CabeloFem.Cabelot[2].OutlineWidth = 0.0f;
	CabeloFem.Cabelof[2].OutlineWidth = 0.0f;
	CabeloFem.Cabelof[3].OutlineWidth = 0.0f;
	CabeloFem.Cabelof[4].OutlineWidth = 0.0f;

	CabeloMasc.Sobrancelhas[0].OutlineWidth = 0.0f;
	CabeloMasc.Sobrancelhas[1].OutlineWidth = 0.0f;

	CabeloMasc.Cabelot[2].OutlineWidth = 0.0f;
	CabeloMasc.Cabelof[2].OutlineWidth = 0.0f;
	CabeloMasc.Cabelof[3].OutlineWidth = 0.0f;
	CabeloMasc.Cabelof[4].OutlineWidth = 0.0f;

	Mulher.Olhos[0].OutlineWidth = 0.0f;
	Mulher.Olhos[1].OutlineWidth = 0.0f;
	Mulher.Olhos[4].OutlineWidth = 0.0f;
	Mulher.Olhos[5].OutlineWidth = 0.0f;
	Mulher.Olhos[10].OutlineWidth = 0.0f;
	Mulher.Olhos[11].OutlineWidth = 0.0f;
	Mulher.Olhos[12].OutlineWidth = 0.0f;
	Mulher.Olhos[13].OutlineWidth = 0.0f;

	Homem.Olhos[0].OutlineWidth = 0.0f;
	Homem.Olhos[1].OutlineWidth = 0.0f;
	Homem.Olhos[5].OutlineWidth = 0.0f;
	Homem.Olhos[6].OutlineWidth = 0.0f;
	Homem.Olhos[7].OutlineWidth = 0.0f;
	Homem.Olhos[8].OutlineWidth = 0.0f;
	
	Mulher.Nariz[5].OutlineWidth = 0.0f;

	Homem.Nariz[5].OutlineWidth = 0.0f;

	Mulher.Boca[2].OutlineWidth = 0.0f;
	Mulher.Boca[3].OutlineWidth = 0.0f;
	Mulher.Boca[6].OutlineWidth = 0.0f;
	Mulher.Boca[7].OutlineWidth = 0.0f;
	Mulher.Boca[8].OutlineWidth = 0.0f;

	RoupaFem.Blusa[2].OutlineWidth = 0.0f;
	RoupaFem.Calca[2].OutlineWidth = 0.0f;

	RoupaMasc.Blusa[2].OutlineWidth = 0.0f;
	RoupaMasc.Calca[2].OutlineWidth = 0.0f;
	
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

	FillMouthColors();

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

	Colore2V(&Homem.Olhos[0],C111);
	Colore2V(&Homem.Olhos[1],C111);

	FillIrisColors();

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

	Scenery::Draw();									//Desenha o fundo
	
	_tabsSelector.RunTabs(_mouseManager);
	
	//O desenho deve ser destrinchado na aba corpos virtuais
    Qual=1;
	
	//Matrix de transformacoes para centralizacao do desenho
	glPushMatrix();
	glTranslatef(320,65,0); 

	if(!Morfo.Gender){//Mulher ou Homem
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

	//The components and the scenery use the default width

	glLineWidth(DEFAULT_OUTLINE_WIDTH);

	std::optional<InterpolationCommand> command =
		_tabsSelector.Run(_mouseManager);

	bool isChanged = command.has_value();

	if (isChanged)
	{
		InterpolationCommand interpolation = command.value();

		_avatarCustomizer.SetInterpolation(interpolation);
	}

	if(_tabsSelector.GetIsCurrent("Fisico")){//tela fisico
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
	}

	if(_tabsSelector.GetIsCurrent("Face")){//tela fisico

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
	}

	if(_tabsSelector.GetIsCurrent("Cabelos")){
		{
			Associa2V(CabeloFem.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloFem.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}{
			Associa2V(CabeloMasc.Cabelot, 3,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
			Associa2V(CabeloMasc.Cabelof, 5,Morfo.TamCabelo.Valor, Morfo.OndCabelo.Valor);
		}
	}

	if(_tabsSelector.GetIsCurrent("Roupas")){
        if (!Morfo.Pelado) ColoreGrupo3V(Mulher.Peitos,C111,6);
        else ColoreGrupo3V(Mulher.Peitos,Cores.Pele,6);
	}

	if(_tabsSelector.GetIsCurrent("Cores")){
		UpdateColors();
		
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

			FillMouthColors();

			ColoreGrupo2V(CabeloFem.Cabelot,Cores.Cabelo,3);
			ColoreGrupo2V(CabeloFem.Cabelof,Cores.Cabelo,5);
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
		}

		FillIrisColors();
	}

	if(_tabsSelector.GetIsCurrent("Corpo-Virtual")){
		if(!strcmp(Funcao,"")){
			CreateAndRunButton(90,300,"Abrir",Funcao);
			CreateAndRunButton(50,200,"Salvar",Funcao);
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
	
	glutInitDisplayMode(
		GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE
	);
    glutInitWindowSize(Janela.x,Janela.y);
    glutInitWindowPosition(10,10);
	
    glutCreateWindow("PANTHEON Zep Tepi");
	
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
