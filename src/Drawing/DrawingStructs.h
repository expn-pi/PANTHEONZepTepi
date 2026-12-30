#pragma once

#include "Color.h"

const float DEFAULT_OUTLINE_WIDTH = 2.0f;

// Where the vertices of a drawing start and end

struct Lim
{
	int Inf;
	int Sup;
};

// The key drawings, for 1, 2 and 3 values

struct Arm1V
{
	Lim Tam[3];
};

struct Arm2V
{
	Arm1V Tam[3];

	// The interpolated drawing

	Lim Aux;
};

struct Arm3V
{
	Arm2V Tam[3];

	// The interpolated drawing

	Lim Aux;
};

// Polygon that changes with 2 values

struct Des2V
{
	Color C;

	int Fechado = 0;

	float OutlineWidth = DEFAULT_OUTLINE_WIDTH;

	Color OutlineColor;

	float V1;
	float V2;

	Arm2V D;
};

// Polygon that changes with 3 values

struct Des3V
{
	Color C;

	int Fechado = 0;

	float OutlineWidth = DEFAULT_OUTLINE_WIDTH;

	Color OutlineColor;

	float V1;
	float V2;
	float V3;

	Arm3V D;
};

// Woman

struct Mulher
{
	Des3V Peitos[6];
	Des2V Bacia[2];
	Des2V Tronco[5];
	Des2V Pes[8];
	Des2V Pernas[10];
	Des2V Bracos[4];
	Des2V Cabeca[5];
	Des2V Boca[9];
	Des2V Olhos[14];
	Des3V Nariz[6];
};

struct RoupaFem
{
	Des2V Blusa[3];
	Des2V Calca[4];
};

struct CabeloFem
{
	Des2V Cabelof[5];
	Des2V Cabelot[3];
	Des2V Sobrancelhas[2];
};

// Man

struct Homem
{
	Des2V Peitoral[6];
	Des2V Bacia[2];
	Des2V Tronco[5];
	Des2V Pes[8];
	Des2V Pernas[10];
	Des2V Bracos[4];
	Des2V Cabeca[5];
	Des2V Boca[3];
	Des2V Olhos[12];
	Des3V Nariz[6];
};

struct RoupaMasc
{
	Des2V Blusa[3];
	Des2V Calca[4];
};

struct CabeloMasc
{
	Des2V Cabelof[5];
	Des2V Cabelot[3];
	Des2V Sobrancelhas[2];
};

// Size of the body and of the face

struct Zoom
{
	float Corpo;
	float Face;
};

struct Cores
{
	Color Pele;
	Color Batom;
	Color Cabelo;
	Color Iris;
};
