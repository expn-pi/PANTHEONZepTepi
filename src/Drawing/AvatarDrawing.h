#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <GL/glut.h>

#include "Color.h"
#include "DrawingStructs.h"

#include "../Customization/Avatar.h"
#include "../Customization/SkinColorInterpolator.h"
#include "../Customization/HairColorInterpolator.h"
#include "../Customization/EyesColorInterpolator.h"

#ifndef CALLBACK
#define CALLBACK
#endif

// How this program shows an avatar. The methods that import,
// interpolate and draw the polygons still have the original code

class AvatarDrawing
{
	#pragma region Attributes

	private:

		// The values of the avatar that is being shown

		Morfo _morfo;

		// Polygons

		Mulher _woman;
		RoupaFem _womanClothes;
		CabeloFem _womanHair;

		Homem _man;
		RoupaMasc _manClothes;
		CabeloMasc _manHair;

		// The vertices of all the polygons

		double _vertices[100000][3];

		unsigned long int _verticesCount = 0;

		// Appearance

		Zoom _zoom;

		Cores _colors;

		SkinColorInterpolator _skinColorInterpolator;
		HairColorInterpolator _hairColorInterpolator;
		EyesColorInterpolator _eyesColorInterpolator;

		// Tessellation

		bool _isTessellated = true;

		// The type that gluTessCallback expects

		using TessCallback = void (CALLBACK*)();

		// The vertices that the tessellation creates. They are
		// static because the callbacks are static too

		inline static GLdouble _newVertices[1000][3];

		inline static int _newVerticesCount = 0;

	#pragma endregion

	#pragma region PublicMethods

	public:

		AvatarDrawing() = default;

		// With all the vertices, the object has 2.4 MB, which is
		// too much for a parameter or for a local variable

		AvatarDrawing(const AvatarDrawing&) = delete;

		// Loads the drawings, only once

		void Load()
		{
			this->_importDrawings();

			this->_setOutlineWidths();

			this->_setFixedParts();
		}

		// Must be called whenever the avatar changes

		void Update(Avatar avatar)
		{
			this->_morfo = avatar.GetMorfo();

			this->_updateZoom();
			this->_updateBody();
			this->_updateFace();
			this->_updateHair();

			this->_updateColors();
			this->_paintGroups();
		}

		void Draw()
		{
			bool isMan = this->_morfo.Gender > 0.0f;

			glPushMatrix();

			glTranslatef(320.0f, 65.0f, 0.0f);

			if (isMan)
			{
				this->_drawMan();
			}
			else
			{
				this->_drawWoman();
			}

			glPopMatrix();
		}

	#pragma endregion

	#pragma region PrivateMethods

	private:

		// Load

		void _importDrawings()
		{
			this->_import2V(this->_woman.Bracos, "Mulher/Bracos");
			this->_import2V(this->_woman.Pernas, "Mulher/Pernas");
			this->_import2V(this->_woman.Pes, "Mulher/Pes");
			this->_import2V(this->_woman.Tronco, "Mulher/Tronco");
			this->_import2V(this->_woman.Bacia, "Mulher/Bacia");
			this->_import3V(this->_woman.Peitos, "Mulher/Peitos");

			this->_import2V(this->_man.Bracos, "Homem/Bracos");
			this->_import2V(this->_man.Pernas, "Homem/Pernas");
			this->_import2V(this->_man.Pes, "Homem/Pes");
			this->_import2V(this->_man.Tronco, "Homem/Tronco");
			this->_import2V(this->_man.Bacia, "Homem/Bacia");
			this->_import2V(
				this->_man.Peitoral, "Homem/Peitoral"
			);

			this->_import2V(
				this->_womanHair.Cabelot, "Mulher/Cabelot"
			);
			this->_import2V(
				this->_womanHair.Cabelof, "Mulher/Cabelof"
			);
			this->_import2V(this->_woman.Cabeca, "Mulher/Cabeca");
			this->_import3V(this->_woman.Nariz, "Mulher/Nariz");
			this->_import2V(this->_woman.Boca, "Mulher/Boca");
			this->_import2V(this->_woman.Olhos, "Mulher/Olhos");
			this->_import2V(
				this->_womanHair.Sobrancelhas,
				"Mulher/Sobrancelhas"
			);

			this->_import2V(
				this->_manHair.Cabelot, "Homem/Cabelot"
			);
			this->_import2V(
				this->_manHair.Cabelof, "Homem/Cabelof"
			);
			this->_import2V(this->_man.Cabeca, "Homem/Cabeca");
			this->_import3V(this->_man.Nariz, "Homem/Nariz");
			this->_import2V(this->_man.Boca, "Homem/Boca");
			this->_import2V(this->_man.Olhos, "Homem/Olhos");
			this->_import2V(
				this->_manHair.Sobrancelhas, "Homem/Sobrancelhas"
			);

			this->_import2V(
				this->_womanClothes.Blusa, "Mulher/Roupas/Blusa"
			);
			this->_import2V(
				this->_womanClothes.Calca, "Mulher/Roupas/Calca"
			);

			this->_import2V(
				this->_manClothes.Blusa, "Homem/Roupas/Blusa"
			);
			this->_import2V(
				this->_manClothes.Calca, "Homem/Roupas/Calca"
			);

			unsigned long int size = this->_verticesCount;

			for (unsigned long int i = 0; i < size; i++)
			{
				this->_vertices[i][2] = 0;
			}
		}

		// Imports the 9 key drawings of a group of polygons

		void _import2V(Des2V Lista[], const char *nome)
		{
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
									Lista[figura].D.Tam[nV1].Tam[nV2].Sup=this->_verticesCount-1;				//Seta Limite superior do poligono
									//fputs("fim",debug);fputs("\n",debug);//debug
									if(nArq==8){
										Lista[figura].D.Aux.Inf=this->_verticesCount;//Aloca espaco para a variavel auxiliar
										this->_verticesCount+= (Lista[figura].D.Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Inf)+1;
										Lista[figura].D.Aux.Sup=this->_verticesCount-1;
									}
								}
								figura++;										//Muda a figura
								TVertAnt=1;
								Lista[figura].D.Tam[nV1].Tam[nV2].Inf=this->_verticesCount;		//Seta Limite inferior do poligono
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
											this->_vertices[this->_verticesCount+cont][0]=((float)(cont+1)/7)*(this->_vertices[this->_verticesCount-1][0])+((float)(6-cont)/7)*atof(s);
											this->_vertices[this->_verticesCount+cont][1]=((float)(cont+1)/7)*(this->_vertices[this->_verticesCount-1][1])+((float)(6-cont)/7)*atof(s2);
										}
										this->_verticesCount=this->_verticesCount+6;
									}
									this->_vertices[this->_verticesCount][0]=atof(s);				//Comando de insercao em x
									//fputs(s,debug);//debug

									this->_vertices[this->_verticesCount][1]=atof(s2);			//Comando de insercao em y
									//fputs(s,debug);fputs("\n",debug);//debug
									TVertAnt=TVert;
									j++;								//incrementa o cont de vertices
									this->_verticesCount++;								//incrementa o topo da memoria
								}
						}
					if(j<10) casas=0;
					if(j>9) casas=1;
					if(j>99) casas=2;
				}
				Lista[figura].D.Tam[nV1].Tam[nV2].Sup=this->_verticesCount-1;							//Seta Limite superior do poligono
				if(nArq==8){
					Lista[figura].D.Aux.Inf=this->_verticesCount;//Aloca espaco para a variavel auxiliar
					this->_verticesCount+= (Lista[figura].D.Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Inf)+1;
					Lista[figura].D.Aux.Sup=this->_verticesCount-1;
				}
				//fputs("fim",debug);fputs("\n",debug);//debug
				fclose(arq);											//Fecha Arquivo
				//fclose(debug);//debug
			}
		}

		// Imports the 27 key drawings of a group of polygons

		void _import3V(Des3V Lista[], const char *nome)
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
									Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Sup=this->_verticesCount-1;//Seta Limite superior do poligono
									//fputs("fim",debug);fputs("\n",debug);//debug
									if (nArq==26){
										Lista[figura].D.Aux.Inf=this->_verticesCount;//Aloca espaco para a variavel auxiliar
										this->_verticesCount+= (Lista[figura].D.Tam[0].Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Tam[0].Inf)+1;
										Lista[figura].D.Aux.Sup=this->_verticesCount-1;
									}
								}
								figura++;										//Muda a figura
								TVertAnt=1;
								Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Inf=this->_verticesCount;		//Seta Limite inferior do poligono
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
											this->_vertices[this->_verticesCount+cont][0]=((float)(cont+1)/7)*(this->_vertices[this->_verticesCount-1][0])+((float)(6-cont)/7)*atof(s);
											this->_vertices[this->_verticesCount+cont][1]=((float)(cont+1)/7)*(this->_vertices[this->_verticesCount-1][1])+((float)(6-cont)/7)*atof(s2);
										}
										this->_verticesCount=this->_verticesCount+6;
									}
									this->_vertices[this->_verticesCount][0]=atof(s);				//Comando de insercao em x
									//fputs(s,debug);//debug

									this->_vertices[this->_verticesCount][1]=atof(s2);			//Comando de insercao em y
									//fputs(s,debug);fputs("\n",debug);//debug
									TVertAnt=TVert;
									j++;								//incrementa o cont de vertices
									this->_verticesCount++;								//incrementa o topo da memoria
								}
						}
					if(j<10) casas=0;
					if(j>9) casas=1;
					if(j>99) casas=2;
				}
				Lista[figura].D.Tam[nV1].Tam[nV2].Tam[nV3].Sup=this->_verticesCount-1;							//Seta Limite superior do poligono
				if (nArq==26){
					Lista[figura].D.Aux.Inf=this->_verticesCount;//Aloca espaco para a variavel auxiliar
					this->_verticesCount+= (Lista[figura].D.Tam[0].Tam[0].Tam[0].Sup) - (Lista[figura].D.Tam[0].Tam[0].Tam[0].Inf)+1;
					Lista[figura].D.Aux.Sup=this->_verticesCount-1;
				}
				//fputs("fim",debug);fputs("\n",debug);//debug*/
				fclose(arq);											//Fecha Arquivo
				//fclose(debug);//debug
			}
		}

		void _setOutlineWidths()
		{
			// The lines inside the face are thinner

			float earsWidth = 1.0f;
			float noseWidth = 1.5f;
			float mouthWidth = 1.5f;
			float eyelidsWidth = 1.5f;
			float irisWidth = 1.0f;

			this->_setOutlineWidth(
				this->_woman.Cabeca, 2, earsWidth
			);
			this->_setOutlineWidth(
				this->_woman.Nariz, 6, noseWidth
			);
			this->_setOutlineWidth(
				this->_woman.Boca, 9, mouthWidth
			);
			this->_setOutlineWidth(
				this->_woman.Olhos, 14, eyelidsWidth
			);

			this->_woman.Olhos[8].OutlineWidth = irisWidth;
			this->_woman.Olhos[9].OutlineWidth = irisWidth;

			this->_setOutlineWidth(
				this->_man.Cabeca, 2, earsWidth
			);
			this->_setOutlineWidth(
				this->_man.Nariz, 6, noseWidth
			);
			this->_setOutlineWidth(
				this->_man.Boca, 3, mouthWidth
			);
			this->_setOutlineWidth(
				this->_man.Olhos, 12, eyelidsWidth
			);

			this->_man.Olhos[2].OutlineWidth = irisWidth;
			this->_man.Olhos[4].OutlineWidth = irisWidth;

			// These polygons have no outline

			this->_woman.Pernas[2].OutlineWidth = 0.0f;

			this->_woman.Pes[2].OutlineWidth = 0.0f;
			this->_woman.Pes[3].OutlineWidth = 0.0f;
			this->_woman.Pes[6].OutlineWidth = 0.0f;
			this->_woman.Pes[7].OutlineWidth = 0.0f;

			this->_woman.Tronco[2].OutlineWidth = 0.0f;
			this->_woman.Tronco[3].OutlineWidth = 0.0f;
			this->_woman.Tronco[4].OutlineWidth = 0.0f;

			this->_woman.Bacia[0].OutlineWidth = 0.0f;
			this->_woman.Bacia[1].OutlineWidth = 0.0f;

			this->_woman.Peitos[2].OutlineWidth = 0.0f;
			this->_woman.Peitos[3].OutlineWidth = 0.0f;

			this->_man.Pernas[9].OutlineWidth = 0.0f;

			this->_man.Pes[2].OutlineWidth = 0.0f;
			this->_man.Pes[3].OutlineWidth = 0.0f;
			this->_man.Pes[6].OutlineWidth = 0.0f;
			this->_man.Pes[7].OutlineWidth = 0.0f;

			this->_man.Tronco[2].OutlineWidth = 0.0f;
			this->_man.Tronco[3].OutlineWidth = 0.0f;
			this->_man.Tronco[4].OutlineWidth = 0.0f;

			this->_man.Bacia[0].OutlineWidth = 0.0f;
			this->_man.Bacia[1].OutlineWidth = 0.0f;

			this->_man.Peitoral[2].OutlineWidth = 0.0f;
			this->_man.Peitoral[3].OutlineWidth = 0.0f;

			this->_woman.Cabeca[4].OutlineWidth = 0.0f;

			this->_man.Cabeca[4].OutlineWidth = 0.0f;

			this->_womanHair.Sobrancelhas[0].OutlineWidth = 0.0f;
			this->_womanHair.Sobrancelhas[1].OutlineWidth = 0.0f;

			this->_womanHair.Cabelot[2].OutlineWidth = 0.0f;
			this->_womanHair.Cabelof[2].OutlineWidth = 0.0f;
			this->_womanHair.Cabelof[3].OutlineWidth = 0.0f;
			this->_womanHair.Cabelof[4].OutlineWidth = 0.0f;

			this->_manHair.Sobrancelhas[0].OutlineWidth = 0.0f;
			this->_manHair.Sobrancelhas[1].OutlineWidth = 0.0f;

			this->_manHair.Cabelot[2].OutlineWidth = 0.0f;
			this->_manHair.Cabelof[2].OutlineWidth = 0.0f;
			this->_manHair.Cabelof[3].OutlineWidth = 0.0f;
			this->_manHair.Cabelof[4].OutlineWidth = 0.0f;

			this->_woman.Olhos[0].OutlineWidth = 0.0f;
			this->_woman.Olhos[1].OutlineWidth = 0.0f;
			this->_woman.Olhos[4].OutlineWidth = 0.0f;
			this->_woman.Olhos[5].OutlineWidth = 0.0f;
			this->_woman.Olhos[10].OutlineWidth = 0.0f;
			this->_woman.Olhos[11].OutlineWidth = 0.0f;
			this->_woman.Olhos[12].OutlineWidth = 0.0f;
			this->_woman.Olhos[13].OutlineWidth = 0.0f;

			this->_man.Olhos[0].OutlineWidth = 0.0f;
			this->_man.Olhos[1].OutlineWidth = 0.0f;
			this->_man.Olhos[5].OutlineWidth = 0.0f;
			this->_man.Olhos[6].OutlineWidth = 0.0f;
			this->_man.Olhos[7].OutlineWidth = 0.0f;
			this->_man.Olhos[8].OutlineWidth = 0.0f;

			this->_woman.Nariz[5].OutlineWidth = 0.0f;

			this->_man.Nariz[5].OutlineWidth = 0.0f;

			this->_woman.Boca[2].OutlineWidth = 0.0f;
			this->_woman.Boca[3].OutlineWidth = 0.0f;
			this->_woman.Boca[6].OutlineWidth = 0.0f;
			this->_woman.Boca[7].OutlineWidth = 0.0f;
			this->_woman.Boca[8].OutlineWidth = 0.0f;

			this->_womanClothes.Blusa[2].OutlineWidth = 0.0f;
			this->_womanClothes.Calca[2].OutlineWidth = 0.0f;

			this->_manClothes.Blusa[2].OutlineWidth = 0.0f;
			this->_manClothes.Calca[2].OutlineWidth = 0.0f;
		}

		void _setOutlineWidth(
			Des2V group[], int size, float width
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].OutlineWidth = width;
			}
		}

		void _setOutlineWidth(
			Des3V group[], int size, float width
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].OutlineWidth = width;
			}
		}

		// What does not change with the avatar

		void _setFixedParts()
		{
			Color black = Color(0.0f, 0.0f, 0.0f);
			Color white = Color(1.0f, 1.0f, 1.0f);
			Color blue = Color(0.0f, 0.0f, 1.0f);

			this->_colors.Batom = Color(1.0f, 0.0f, 0.0f);

			// Eyebrows

			this->_paintGroup2V(
				this->_womanHair.Sobrancelhas, 2, black
			);
			this->_paintGroup2V(
				this->_manHair.Sobrancelhas, 2, black
			);

			this->_updateGroup2V(
				this->_womanHair.Sobrancelhas, 2, 0.0f, 0.0f
			);
			this->_updateGroup2V(
				this->_manHair.Sobrancelhas, 2, 0.0f, 0.0f
			);

			// Clothes

			this->_paintGroup2V(
				this->_womanClothes.Blusa, 3, white
			);
			this->_paintGroup2V(
				this->_womanClothes.Calca, 3, blue
			);

			this->_paintGroup2V(
				this->_manClothes.Blusa, 3, white
			);
			this->_paintGroup2V(
				this->_manClothes.Calca, 3, blue
			);

			// White of the eyes

			this->_woman.Olhos[0].C = white;
			this->_woman.Olhos[1].C = white;

			this->_man.Olhos[0].C = white;
			this->_man.Olhos[1].C = white;
		}

		// Shapes

		// Adjusts the body and the face to the height

		void _updateZoom()
		{
			float valor = this->_morfo.Altura.Valor;

			if(valor <0){
				this->_zoom.Corpo=(80*(1+valor))+(36.34*(-valor));
				this->_zoom.Face=(80*(1+valor))+(51.8*(-valor));
			}else{
				this->_zoom.Corpo=(80*(1-valor))+(111.4*(valor));
				this->_zoom.Face=(80*(1-valor))+(96.31*(valor));
			}
		}

		void _updateBody()
		{
			Morfo morfo = this->_morfo;

			// Each part is shown with the average between its
			// value and the general one

			float muscles = morfo.Musculos.Valor;
			float fat = morfo.Gordura.Valor;

			float trunkMuscles =
				(muscles + morfo.MuscTronco.Valor) / 2;
			float trunkFat =
				(fat + morfo.GordTronco.Valor) / 2;

			float legsMuscles =
				(muscles + morfo.MuscPernas.Valor) / 2;
			float legsFat =
				(fat + morfo.GordPernas.Valor) / 2;

			float breasts = morfo.TamPeitos.Valor;

			// Woman

			this->_updateGroup2V(
				this->_woman.Bracos, 4, trunkMuscles, trunkFat
			);
			this->_updateGroup2V(
				this->_woman.Pernas, 10, legsMuscles, legsFat
			);
			this->_updateGroup2V(
				this->_woman.Pes, 8, legsMuscles, legsFat
			);
			this->_updateGroup2V(
				this->_woman.Tronco, 5, trunkMuscles, trunkFat
			);
			this->_updateGroup2V(
				this->_woman.Bacia, 2, legsMuscles, legsFat
			);
			this->_updateGroup3V(
				this->_woman.Peitos, 6, breasts, trunkMuscles,
				trunkFat
			);

			this->_updateGroup2V(
				this->_womanClothes.Blusa, 3, trunkMuscles,
				trunkFat
			);
			this->_updateGroup2V(
				this->_womanClothes.Calca, 4, legsMuscles, legsFat
			);

			// Man

			this->_updateGroup2V(
				this->_man.Bracos, 4, trunkMuscles, trunkFat
			);
			this->_updateGroup2V(
				this->_man.Pernas, 10, legsMuscles, legsFat
			);
			this->_updateGroup2V(
				this->_man.Pes, 8, legsMuscles, legsFat
			);
			this->_updateGroup2V(
				this->_man.Tronco, 5, trunkMuscles, trunkFat
			);
			this->_updateGroup2V(
				this->_man.Bacia, 2, legsMuscles, legsFat
			);
			this->_updateGroup2V(
				this->_man.Peitoral, 6, trunkMuscles, trunkFat
			);

			this->_updateGroup2V(
				this->_manClothes.Blusa, 3,
				trunkMuscles, trunkFat
			);
			this->_updateGroup2V(
				this->_manClothes.Calca, 4, legsMuscles, legsFat
			);
		}

		void _updateFace()
		{
			Morfo morfo = this->_morfo;

			// The average, as in the body

			float fat = morfo.Gordura.Valor;

			float faceFat = (fat + morfo.GordFace.Valor) / 2;

			float chin = morfo.Queixo.Valor;

			float mouthSize = morfo.TamBoca.Valor;
			float mouthWidth = morfo.LarBoca.Valor;

			float noseSize = morfo.TamNariz.Valor;
			float noseWidth = morfo.LarNariz.Valor;
			float noseInclination = morfo.IncNariz.Valor;

			float eyesSize = morfo.TamOlhos.Valor;
			float eyesInclination = morfo.IncOlhos.Valor;

			// Woman

			this->_updateGroup2V(
				this->_woman.Cabeca, 5, chin, faceFat
			);
			this->_updateGroup2V(
				this->_woman.Boca, 9, mouthSize, mouthWidth
			);
			this->_updateGroup3V(
				this->_woman.Nariz, 6, noseSize, noseWidth,
				noseInclination
			);
			this->_updateGroup2V(
				this->_woman.Olhos, 14,
				eyesSize, eyesInclination
			);

			// Man

			this->_updateGroup2V(
				this->_man.Cabeca, 5, chin, faceFat
			);
			this->_updateGroup2V(
				this->_man.Boca, 3, mouthSize, mouthWidth
			);
			this->_updateGroup3V(
				this->_man.Nariz, 6, noseSize, noseWidth,
				noseInclination
			);
			this->_updateGroup2V(
				this->_man.Olhos, 12, eyesSize, eyesInclination
			);
		}

		void _updateHair()
		{
			float size = this->_morfo.TamCabelo.Valor;
			float curliness = this->_morfo.OndCabelo.Valor;

			this->_updateGroup2V(
				this->_womanHair.Cabelot, 3, size, curliness
			);
			this->_updateGroup2V(
				this->_womanHair.Cabelof, 5, size, curliness
			);

			this->_updateGroup2V(
				this->_manHair.Cabelot, 3, size, curliness
			);
			this->_updateGroup2V(
				this->_manHair.Cabelof, 5, size, curliness
			);
		}

		void _updateGroup2V(
			Des2V group[], int size,
			float value_1, float value_2
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].V1 = value_1;
				group[i].V2 = value_2;

				this->_interpolate2V(group[i]);
			}
		}

		void _updateGroup3V(
			Des3V group[], int size,
			float value_1, float value_2, float value_3
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].V1 = value_1;
				group[i].V2 = value_2;
				group[i].V3 = value_3;

				this->_interpolate3V(group[i]);
			}
		}

		void _interpolate2V(Des2V Pol)
		{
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
					this->_vertices[a+i][j]=
						((this->_vertices[pp+i][j])*(1-Va1)*(1-Va2))+
						((this->_vertices[pg+i][j])*(1-Va1)*Va2)+
						(this->_vertices[gp+i][j]*Va1*(1-Va2))+
						(this->_vertices[gg+i][j]*Va1*Va2);
			}
		}

		void _interpolate3V(Des3V Pol)
		{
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
					this->_vertices[a+i][j]=
						((this->_vertices[ppp+i][j])*(1-Va1)*(1-Va2)*(1-Va3))+
						((this->_vertices[ppg+i][j])*(1-Va1)*(1-Va2)*(Va3))+
						((this->_vertices[pgp+i][j])*(1-Va1)*(Va2)*(1-Va3))+
						((this->_vertices[pgg+i][j])*(1-Va1)*(Va2)*(Va3))+
						((this->_vertices[gpp+i][j])*(Va1)*(1-Va2)*(1-Va3))+
						((this->_vertices[gpg+i][j])*(Va1)*(1-Va2)*(Va3))+
						((this->_vertices[ggp+i][j])*(Va1)*(Va2)*(1-Va3))+
						((this->_vertices[ggg+i][j])*(Va1)*(Va2)*(Va3));
			}
		}

		// Colors

		void _updateColors()
		{
			Morfo morfo = this->_morfo;

			this->_colors.Pele =
				this->_skinColorInterpolator.GetColor(
					morfo.SkinMelanin, morfo.SkinHue
				);

			this->_colors.Iris =
				this->_eyesColorInterpolator.GetColor(
					morfo.EyesMelanin, morfo.EyesHue
				);

			this->_colors.Cabelo =
				this->_hairColorInterpolator.GetColor(
					morfo.HairMelanin, morfo.HairHue
				);
		}

		void _paintGroups()
		{
			Color skin = this->_colors.Pele;
			Color hair = this->_colors.Cabelo;

			// Woman

			this->_paintGroup2V(this->_woman.Bracos, 4, skin);
			this->_paintGroup2V(this->_woman.Pernas, 10, skin);
			this->_paintGroup2V(this->_woman.Pes, 8, skin);
			this->_paintGroup2V(this->_woman.Tronco, 5, skin);
			this->_paintGroup2V(this->_woman.Bacia, 2, skin);
			this->_paintGroup2V(this->_woman.Cabeca, 5, skin);

			this->_woman.Nariz[5].C = skin;

			this->_paintGroup2V(
				this->_womanHair.Cabelot, 3, hair
			);
			this->_paintGroup2V(
				this->_womanHair.Cabelof, 5, hair
			);

			this->_paintBreasts();
			this->_paintMouth();

			// Man

			this->_paintGroup2V(this->_man.Bracos, 4, skin);
			this->_paintGroup2V(this->_man.Pernas, 10, skin);
			this->_paintGroup2V(this->_man.Pes, 8, skin);
			this->_paintGroup2V(this->_man.Tronco, 5, skin);
			this->_paintGroup2V(this->_man.Bacia, 2, skin);
			this->_paintGroup2V(this->_man.Peitoral, 6, skin);
			this->_paintGroup2V(this->_man.Cabeca, 5, skin);

			this->_man.Nariz[5].C = skin;

			this->_paintGroup2V(this->_manHair.Cabelot, 3, hair);
			this->_paintGroup2V(this->_manHair.Cabelof, 5, hair);

			// Both

			this->_paintIris();
		}

		// When the avatar is dressed,
		//		the breasts are drawn over
		//			the blouse, so they have its color

		void _paintBreasts()
		{
			Color color = Color(1.0f, 1.0f, 1.0f);

			bool isNaked = this->_morfo.Pelado > 0.0f;

			if (isNaked)
			{
				color = this->_colors.Pele;
			}

			this->_paintGroup3V(this->_woman.Peitos, 6, color);
		}

		void _paintMouth()
		{
			Color white = Color(1.0f, 1.0f, 1.0f);

			// The lipstick is blended
			//		with the color of the skin

			Color mouth =
				Color::BlendColors(
					0.3f, this->_colors.Pele,
					this->_colors.Batom
				);

			Color mouthShine =
				Color::BlendColors(0.3f, mouth, white);

			this->_paintGroup2V(this->_woman.Boca, 9, mouth);

			this->_woman.Boca[8].C = mouthShine;
		}

		void _paintIris()
		{
			Color iris = this->_colors.Iris;

			Color white = Color(1.0f, 1.0f, 1.0f);
			Color black = Color(0.0f, 0.0f, 0.0f);

			Color irisBlended =
				Color::BlendColors(0.4f, iris, white);

			Color irisOutline =
				Color::BlendColors(0.6f, iris, black);

			this->_woman.Olhos[8].C = iris;
			this->_woman.Olhos[9].C = iris;
			this->_woman.Olhos[12].C = irisBlended;
			this->_woman.Olhos[13].C = irisBlended;

			this->_woman.Olhos[8].OutlineColor = irisOutline;
			this->_woman.Olhos[9].OutlineColor = irisOutline;

			this->_man.Olhos[2].C = iris;
			this->_man.Olhos[4].C = iris;
			this->_man.Olhos[7].C = irisBlended;
			this->_man.Olhos[8].C = irisBlended;

			this->_man.Olhos[2].OutlineColor = irisOutline;
			this->_man.Olhos[4].OutlineColor = irisOutline;
		}

		void _paintGroup2V(
			Des2V group[], int size, Color color
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].C = color;
			}
		}

		void _paintGroup3V(
			Des3V group[], int size, Color color
		)
		{
			for (int i = 0; i < size; i++)
			{
				group[i].C = color;
			}
		}

		// Draw

		void _drawWoman()
		{
			// Distance from the body to the head

			float head_y = this->_zoom.Corpo * 2.227f;

			float bodySize = this->_zoom.Corpo;
			float faceSize = this->_zoom.Face;

			bool isNotBald = !this->_morfo.Careca;
			bool isDressed = !this->_morfo.Pelado;

			// Back of the hair

			glPushMatrix();

			glTranslatef(0.0f, head_y, 0.0f);
			glScalef(faceSize, faceSize, 1.0f);

			if (isNotBald)
			{
				this->_drawGroup2V(this->_womanHair.Cabelot, 3);
			}

			glPopMatrix();

			// Body

			glPushMatrix();

			glScalef(bodySize, bodySize, 1.0f);

			this->_drawGroup2V(this->_woman.Bracos, 4);
			this->_drawGroup2V(this->_woman.Pernas, 10);
			this->_drawGroup2V(this->_woman.Pes, 8);
			this->_drawGroup2V(this->_woman.Tronco, 5);
			this->_drawGroup2V(this->_woman.Bacia, 2);

			if (isDressed)
			{
				this->_drawGroup2V(this->_womanClothes.Calca, 4);
				this->_drawGroup2V(this->_womanClothes.Blusa, 3);
			}

			this->_drawGroup3V(this->_woman.Peitos, 6);

			glPopMatrix();

			// Head

			glPushMatrix();

			glTranslatef(0.0f, head_y, 0.0f);
			glScalef(faceSize, faceSize, 1.0f);

			this->_drawGroup2V(this->_woman.Cabeca, 5);
			this->_drawGroup2V(this->_woman.Boca, 9);
			this->_drawGroup3V(this->_woman.Nariz, 6);
			this->_drawGroup2V(this->_woman.Olhos, 14);
			this->_drawGroup2V(this->_womanHair.Sobrancelhas, 2);

			if (isNotBald)
			{
				this->_drawGroup2V(this->_womanHair.Cabelof, 5);
			}

			glPopMatrix();
		}

		void _drawMan()
		{
			// Distance from the body to the head

			float head_y = this->_zoom.Corpo * 2.744f;

			float bodySize = this->_zoom.Corpo;
			float faceSize = this->_zoom.Face;

			bool isNotBald = !this->_morfo.Careca;
			bool isDressed = !this->_morfo.Pelado;

			// Back of the hair

			glPushMatrix();

			glTranslatef(0.0f, head_y, 0.0f);
			glScalef(faceSize, faceSize, 1.0f);

			if (isNotBald)
			{
				this->_drawGroup2V(this->_manHair.Cabelot, 3);
			}

			glPopMatrix();

			// Body

			glPushMatrix();

			glScalef(bodySize, bodySize, 1.0f);

			this->_drawGroup2V(this->_man.Bracos, 4);
			this->_drawGroup2V(this->_man.Pernas, 10);
			this->_drawGroup2V(this->_man.Pes, 8);
			this->_drawGroup2V(this->_man.Tronco, 5);
			this->_drawGroup2V(this->_man.Bacia, 2);
			this->_drawGroup2V(this->_man.Peitoral, 6);

			if (isDressed)
			{
				this->_drawGroup2V(this->_manClothes.Calca, 4);
				this->_drawGroup2V(this->_manClothes.Blusa, 3);
			}

			glPopMatrix();

			// Head

			glPushMatrix();

			glTranslatef(0.0f, head_y, 0.0f);
			glScalef(faceSize, faceSize, 1.0f);

			this->_drawGroup2V(this->_man.Cabeca, 5);
			this->_drawGroup2V(this->_man.Boca, 3);
			this->_drawGroup3V(this->_man.Nariz, 6);
			this->_drawGroup2V(this->_man.Olhos, 12);
			this->_drawGroup2V(this->_manHair.Sobrancelhas, 2);

			if (isNotBald)
			{
				this->_drawGroup2V(this->_manHair.Cabelof, 5);
			}

			glPopMatrix();
		}

		void _drawGroup2V(Des2V group[], int size)
		{
			for (int i = 0; i < size; i++)
			{
				this->_drawPolygon2V(group[i]);
			}
		}

		void _drawGroup3V(Des3V group[], int size)
		{
			for (int i = 0; i < size; i++)
			{
				this->_drawPolygon3V(group[i]);
			}
		}

		void _drawPolygon2V(Des2V Pol)
		{
			int i,I,S;
			I=Pol.D.Aux.Inf;
			S=Pol.D.Aux.Sup;

			float width = Pol.OutlineWidth;

			Color color = Pol.OutlineColor;

			if(!Pol.Fechado){
				this->_drawOutline(
					GL_LINE_STRIP, I, S, width, color
				);
			}
			else{
				//Desenha o Poligono
				Pol.C.Activate();

				if(this->_isTessellated)
				{
					//Qualidade Superior
					this->_tessellate(I,S);
				}
				else{
					//Qualidade Inferior
					glBegin(GL_POLYGON);
						for(i=I;i<=S;i++)
							glVertex2f(
								this->_vertices[i][0],
								this->_vertices[i][1]
							);
					glEnd();
				}

				this->_drawOutline(
					GL_LINE_LOOP, I, S, width, color
				);
			}
		}

		void _drawPolygon3V(Des3V Pol)
		{
			int i,I,S;
			I=Pol.D.Aux.Inf;
			S=Pol.D.Aux.Sup;

			float width = Pol.OutlineWidth;

			Color color = Pol.OutlineColor;

			if(!Pol.Fechado)
			{
				this->_drawOutline(
					GL_LINE_STRIP, I, S, width, color
				);
			}
			else
			{
				Pol.C.Activate();
				
				glBegin(GL_POLYGON);//Desenha o Poligono
					for(i=I;i<=S;i++)
						glVertex2f(
							(
								this->_vertices[i][0]),
								(this->_vertices[i][1]
							)
						);
				glEnd();

				this->_drawOutline(
					GL_LINE_LOOP, I, S, width, color
				);
			}
		}

		void _drawOutline(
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
					double x = this->_vertices[i][0];
					double y = this->_vertices[i][1];

					glVertex2d(x, y);
				}

				glEnd();
			}
		}

		// Tessellation

		// Divides a concave polygon into convex ones

		void _tessellate(int inicio, int fim)
		{
			AvatarDrawing::_newVerticesCount=0;

			GLUtesselator *tobj;

			tobj = gluNewTess();
			gluTessCallback(
				tobj, GLU_TESS_VERTEX,
				(TessCallback) glVertex3dv
			);
			gluTessCallback(
				tobj, GLU_TESS_BEGIN,
				(TessCallback) AvatarDrawing::_beginCallback
			);
			gluTessCallback(
				tobj, GLU_TESS_END,
				(TessCallback) AvatarDrawing::_endCallback
			);
			gluTessCallback(
				tobj, GLU_TESS_ERROR,
				(TessCallback) AvatarDrawing::_errorCallback
			);
			gluTessCallback(
				tobj, GLU_TESS_COMBINE,
				(TessCallback) AvatarDrawing::_combineCallback
			);

			glShadeModel(GL_FLAT);
			gluTessBeginPolygon(tobj, NULL);
				gluTessBeginContour(tobj);
				for(int i=inicio;i<=fim;i++){
					gluTessVertex(tobj, this->_vertices[i],
					this->_vertices[i]);
				}
				gluTessEndContour(tobj);
			gluTessEndPolygon(tobj);

			gluDeleteTess(tobj);
		}

		// GLU calls the methods below, so they must be static

		static void CALLBACK _beginCallback(GLenum which)
		{
			glBegin(which);
		}

		static void CALLBACK _endCallback()
		{
			glEnd();
		}

		static void CALLBACK _errorCallback(
			GLenum errorCode
		)
		{
			const GLubyte *estring;

			estring = gluErrorString(errorCode);
			fprintf(stderr, "Tessellation Error: %s\n", estring);
			exit(0);
		}

		// Two edges that cross need a new vertex

		static void CALLBACK _combineCallback(
			GLdouble coords[3], GLdouble *vertex_data[4],
			GLfloat weight[4], GLdouble **dataOut
		)
		{
			int index = AvatarDrawing::_newVerticesCount;

			GLdouble *vertex = AvatarDrawing::_newVertices[index];

			AvatarDrawing::_newVerticesCount++;

			vertex[0] = coords[0];
			vertex[1] = coords[1];
			vertex[2] = coords[2];

			*dataOut = vertex;
		}

	#pragma endregion
};
