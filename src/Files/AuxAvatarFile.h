#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>
#include <optional>

#include "AuxOldColors.h"

#include "../Drawing/Color.h"

#include "../Auxiliary/AuxStr.h"

#include "../Customization/Avatar.h"
#include "../Customization/SkinColorInterpolator.h"
#include "../Customization/HairColorInterpolator.h"
#include "../Customization/EyesColorInterpolator.h"

// The code of Open and Save is still the original one

class AuxAvatarFile
{
	public:

		// Open

		// Returns nothing when the file does not exist. The
		// baldness and the nakedness are not in the files, and
		// stay as they are in the avatar received

		static std::optional<Avatar> Open(
			const char* name, Avatar avatar
		)
		{
			FILE *fileObject;
			char text[1000];
			char aux1[1000];
			char aux2[1000];
			const char *extension=".xml";
			const char *prefix="Arquivos/";
			char fileName[50]="";

			strcat(fileName,prefix);
			strcat(fileName,name);
			strcat(fileName,extension);

			if((fileObject=fopen(fileName,"rt"))==NULL){
				return std::nullopt;
			}else{
				AuxAvatarFile::_readText(fileObject,text);

				fclose(fileObject);

				Morfo Morfo = avatar.GetMorfo();

				bool isOldVersion =
					AuxAvatarFile::_getIsOldVersion(text);

				if (isOldVersion)
				{
					AuxAvatarFile::
						_readOldGenderAndColors(text, Morfo);
				}
				else
				{
					AuxAvatarFile::
						_readGenderAndColors(text, Morfo);
				}

				{//Altura
					AuxStr::Atributo(text,"altura",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.Altura.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Seios
					AuxStr::Atributo(text,"seios",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.TamPeitos.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Musculatura
					AuxStr::Atributo(text,"musculos",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.Musculos.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Musculo tronco
					AuxStr::Atributo(text,"musculos",aux1);
					AuxStr::Atributo(aux1,"tronco",aux2);
					Morfo.MuscTronco.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Musculo Perna
					AuxStr::Atributo(text,"musculos",aux1);
					AuxStr::Atributo(aux1,"pernas",aux2);
					Morfo.MuscPernas.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Gordura
					AuxStr::Atributo(text,"gordura",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.Gordura.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Gordura Tronco
					AuxStr::Atributo(text,"gordura",aux1);
					AuxStr::Atributo(aux1,"tronco",aux2);
					Morfo.GordTronco.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Gordura Pernas
					AuxStr::Atributo(text,"gordura",aux1);
					AuxStr::Atributo(aux1,"pernas",aux2);
					Morfo.GordPernas.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Gordura Face
					AuxStr::Atributo(text,"gordura",aux1);
					AuxStr::Atributo(aux1,"face",aux2);
					Morfo.GordFace.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Queixo
					AuxStr::Atributo(text,"queixo",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.Queixo.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Tamanho Boca
					AuxStr::Atributo(text,"boca",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.TamBoca.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Largura Boca
					AuxStr::Atributo(text,"boca",aux1);
					AuxStr::Atributo(aux1,"largura",aux2);
					Morfo.LarBoca.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Tamanho Olhos
					AuxStr::Atributo(text,"olhos",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.TamOlhos.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Largura Boca
					AuxStr::Atributo(text,"olhos",aux1);
					AuxStr::Atributo(aux1,"inclinacao",aux2);
					Morfo.IncOlhos.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Tamanho Nariz
					AuxStr::Atributo(text,"nariz",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.TamNariz.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Largura Nariz
					AuxStr::Atributo(text,"nariz",aux1);
					AuxStr::Atributo(aux1,"largura",aux2);
					Morfo.LarNariz.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Inclinacao Nariz
					AuxStr::Atributo(text,"nariz",aux1);
					AuxStr::Atributo(aux1,"inclinacao",aux2);
					Morfo.IncNariz.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Tamanho Cabelos
					AuxStr::Atributo(text,"cabelos",aux1);
					AuxStr::Valor(aux1,aux2);
					Morfo.TamCabelo.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}
				{//Ondulacao Cabelos
					AuxStr::Atributo(text,"cabelos",aux1);
					AuxStr::Atributo(aux1,"ondulacao",aux2);
					Morfo.OndCabelo.Valor = atof(aux2);
					strcpy(aux1,"");
					strcpy(aux2,"");
				}

				avatar.SetMorfo(Morfo);

				return avatar;
			}
		}

		// Save

		static bool Save(const char* name, Avatar avatar)
		{
			Morfo Morfo = avatar.GetMorfo();

			FILE *arq;
			const char *Extencao=".xml";
			const char *Prefixo="Arquivos/";
			char Limpo[50]="";
			strcat(Limpo,Prefixo);
			strcat(Limpo,name);
			strcat(Limpo,Extencao);

			if((arq=fopen(Limpo,"wt"))==NULL){
				return false;
			}else{
				fputs("<?xml  version=\"1.0\" encoding=\"UTF-8\"?>",arq);

				fputs("\n<cv version=\"0.2\">", arq);

				float gender = -1.0f;

				bool isMan = Morfo.Gender > 0.0f;

				if (isMan)
				{
					gender = 1.0f;
				}

				AuxAvatarFile::
					_saveValue(
						arq, "gender", gender
					);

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

					if(Morfo.Gordura.Valor){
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

					AuxAvatarFile::
						_saveValue(
							arq, "melanin", Morfo.SkinMelanin
						);
					AuxAvatarFile::
						_saveValue(
							arq, "hue", Morfo.SkinHue
						);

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
					Morfo.TamOlhos.Valor ||
					Morfo.IncOlhos.Valor ||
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

					AuxAvatarFile::
						_saveValue(
							arq, "melanin", Morfo.EyesMelanin
						);
					AuxAvatarFile::
						_saveValue(
							arq, "hue", Morfo.EyesHue
						);

					fputs("</olhos>",arq);
				}

				bool isHairChanged =
					Morfo.TamCabelo.Valor ||
					Morfo.OndCabelo.Valor ||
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

					AuxAvatarFile::
						_saveValue(
							arq, "melanin", Morfo.HairMelanin
						);
					AuxAvatarFile::
						_saveValue(
							arq, "hue", Morfo.HairHue
						);

					fputs("</cabelos>",arq);
				}

				fputs("\n</cv>",arq);
				fclose(arq);

				return true;
			}
		}

	private:

		// Reading

		static void _readText(FILE *arq,char *s)
		{
			int i=0;
			fseek(arq, 0, SEEK_SET);
			while((s[i++]=fgetc(arq))!=EOF);
			s[i]='\0';
		}

		// The files without a version are from 0.1

		static bool _getIsOldVersion(const char *text)
		{
			const char *version = strstr(text, "<cv version=");

			return version == nullptr;
		}

		static float _readValue(
			char *text, const char *tag
		)
		{
			char valueText[1000];

			AuxStr::Atributo(text, tag, valueText);

			double value = atof(valueText);

			return (float)value;
		}

		static void _readGenderAndColors(
			char *text, Morfo& Morfo
		)
		{
			float gender =
				AuxAvatarFile::_readValue(text, "gender");

			bool isMan = gender > 0.0f;

			Morfo.Gender = (float)isMan;

			char skin[1000];
			char eyes[1000];
			char hair[1000];

			AuxStr::Atributo(text, "pele", skin);
			AuxStr::Atributo(text, "olhos", eyes);
			AuxStr::Atributo(text, "cabelos", hair);

			Morfo.SkinMelanin =
				AuxAvatarFile::_readValue(skin, "melanin");
			Morfo.SkinHue =
				AuxAvatarFile::_readValue(skin, "hue");

			Morfo.EyesMelanin =
				AuxAvatarFile::_readValue(eyes, "melanin");
			Morfo.EyesHue =
				AuxAvatarFile::_readValue(eyes, "hue");

			Morfo.HairMelanin =
				AuxAvatarFile::_readValue(hair, "melanin");
			Morfo.HairHue =
				AuxAvatarFile::_readValue(hair, "hue");
		}

		static void _readOldGenderAndColors(
			char *text, Morfo& Morfo
		)
		{
			char *attribute = strstr(text, "sexo");

			// The letter comes after sexo="

			char gender = attribute[6];

			bool isMan = gender != 'f';

			Morfo.Gender = (float)isMan;

			Color skin = AuxOldColors::GetSkinColor(text);
			Color eyes = AuxOldColors::GetEyesColor(text);
			Color hair = AuxOldColors::GetHairColor(text);

			SkinColorInterpolator skinInterpolator =
				SkinColorInterpolator();

			std::vector<float> skinValues =
				skinInterpolator.GetClosestValues(skin);

			Morfo.SkinMelanin = skinValues[0];
			Morfo.SkinHue = skinValues[1];

			EyesColorInterpolator eyesInterpolator =
				EyesColorInterpolator();

			std::vector<float> eyesValues =
				eyesInterpolator.GetClosestValues(eyes);

			Morfo.EyesMelanin = eyesValues[0];
			Morfo.EyesHue = eyesValues[1];

			HairColorInterpolator hairInterpolator =
				HairColorInterpolator();

			std::vector<float> hairValues =
				hairInterpolator.GetClosestValues(hair);

			Morfo.HairMelanin = hairValues[0];
			Morfo.HairHue = hairValues[1];
		}

		// Writing

		// The values at 0 are not saved

		static void _saveValue(
			FILE *file, const char *tag, float value
		)
		{
			bool isNotZero = value != 0.0f;

			if (isNotZero)
			{
				fprintf(file, "\n<%s>%f</%s>", tag, value, tag);
			}
		}
};
