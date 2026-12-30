#include <stdlib.h>
#include <GL/glut.h>

#include "Drawing/Scenery.h"
#include "Drawing/AvatarDrawing.h"

#include "Auxiliary/AuxDraw.h"
#include "Auxiliary/AuxOpenGl.h"

#include "Input/MouseManager.h"

#include "Components/TabsSelector.h"

#include "Customization/Avatar.h"

MouseManager _mouseManager = MouseManager();

TabsSelector _tabsSelector = TabsSelector();

Avatar _avatar = Avatar();

AvatarDrawing _avatarDrawing = AvatarDrawing();

//Variaveis da Janela
struct Janela{																				
	int Max_x;
	int Max_y;
	int x;
	int y;	
}Janela;

void TeclasEspeciais(int key, int x, int y){

}

void GerenciaTeclado(unsigned char key, int x, int y)
{
	_tabsSelector.UpdateText(key);

	glutPostRedisplay();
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

//The drawing and the components follow the new avatar

void SetAvatar(Avatar avatar)
{
	_avatar = avatar;

	_avatarDrawing.Update(_avatar);

	std::vector<InterpolationCommand> commands =
		_avatar.GetInterpolations();

	for (InterpolationCommand command : commands)
	{
		_tabsSelector.SetInterpolation(command);
	}
}

void Desenha(void){
	
    glMatrixMode(GL_MODELVIEW);

	// Limpa a janela de visualizacao
	//		com a cor de fundo especificada
	glLoadIdentity(); 

	glClear(GL_COLOR_BUFFER_BIT);

	//Desenha o fundo
	Scenery::Draw();									
	
	_tabsSelector.RunTabs(_mouseManager);
	
	_avatarDrawing.Draw();

	//The components and the scenery use the default width

	glLineWidth(DEFAULT_OUTLINE_WIDTH);

	std::optional<InterpolationCommand> command =
		_tabsSelector.Run(_mouseManager);

	bool isChanged = command.has_value();

	if (isChanged)
	{
		InterpolationCommand interpolation = command.value();

		_avatar.SetInterpolation(interpolation);

		_avatarDrawing.Update(_avatar);
	}

	std::optional<Avatar> openedAvatar =
		_tabsSelector.RunFiles(_mouseManager, _avatar);

	bool isOpened = openedAvatar.has_value();

	if (isOpened)
	{
		Avatar avatar = openedAvatar.value();

		SetAvatar(avatar);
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

	glLineWidth(DEFAULT_OUTLINE_WIDTH);
	glClearColor(0, 0, 0, 1.0f);

	_avatarDrawing.Load();
	_avatarDrawing.Update(_avatar);

    glutMainLoop();
	
	return 1;
}
