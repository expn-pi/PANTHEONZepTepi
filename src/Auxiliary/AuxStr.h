#pragma once

#include <string.h>

class AuxStr
{
	public:

		static char *Atributo(char *s1,const char *s2,char *aux)
		{
	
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
				int indice2 = AuxStr::r_strstr(s1,s2)-s1-2;
				return AuxStr::str_pedaco(s1,aux,indice1, indice2);
			}
		}

		static void Valor(char *s1,char *s2)
		{
			int i;
			for(i=0;i<8;i++) s2[i]=s1[i];
			s2[8]='\0';
		}

	private:

		static char *r_strstr(char *s1,const char *s2)
		{
			int i, j, k, esquerda =0;

			for(i=0;s1[i];i++)
				for(j=i, k=0; s1[j]==s2[k];j++,k++)
					if(! s2[k+1])
						esquerda = i;
			return((esquerda) ? s1+esquerda: NULL);
		}

		static char *str_pedaco(
			char *s,char *aux, int inicio, int fim
		)
		{
			int i;
			for(i=inicio;i<fim;i++)
				aux[i-inicio]=s[i];
			aux[fim-inicio]='\0';
			return aux;
		}
};
