// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <signal.h>
#include <iostream>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

struct ParamHilo {
	CMundo* mundo;
	int indice;
};
void* hilo_conexiones(void* d)
{
	CMundo* p = (CMundo*) d;
	p->GestionaConexiones();
	return NULL;
}
void* hilo_comandos(void* d)
{
	ParamHilo* param = (ParamHilo*) d;
	CMundo* p = param->mundo;
	int idx = param->indice;
	delete param;
	p->RecibeComandosJugador(idx);
	return NULL;
}
CMundo::CMundo()
{
	Init();
}
CMundo::~CMundo()
{
	close(fd_logger);
	servidor.Close();
	for(size_t i = 0; i < conexiones.size(); i++) {
		conexiones[i].Close();
	}
	pthread_cancel(thid_conexiones);
}
void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}
void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	/*char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);*/
	char cad[120];
	const char* n1 = (nombres.size() > 0) ? nombres[0].c_str() : "Jugador1";
	const char* n2 = (nombres.size() > 1) ? nombres[1].c_str() : "Jugador2";
	sprintf(cad, "%s: %d", n1, puntos1);
	print(cad, 10, 0, 1, 1, 1);
	sprintf(cad, "%s: %d", n2, puntos2);
	print(cad, 650, 0, 1, 1, 1);
	
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}
void CMundo::OnTimer(int value)
{	
	int i;
	if (conexiones.empty()) {
		return;
	}

	const char* n1 = (nombres.size() > 0) ? nombres[0].c_str() : "Jugador1";
	const char* n2 = (nombres.size() > 1) ? nombres[1].c_str() : "Jugador2";

	char cad[256] = {0};
	sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d %s %s",
		esfera.centro.x, esfera.centro.y,
		jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2,
		jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2,
		puntos1, puntos2, n1, n2);

	for (size_t i = 0; i < conexiones.size(); i++) {
		conexiones[i].Send(cad, sizeof(cad));
	}
	
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
	esfera.Mueve(0.025f);
	
	for(i = 0; i < paredes.size(); i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);
	
	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;
		char msg2[128];
		int len2 = sprintf(msg2, "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n", puntos2);
		write(fd_logger,msg2,len2);
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;
		char msg1[128];
		int len1 = sprintf(msg1,"JUgador 1 marca 1 punto, lleva un total de %d puntos.\n", puntos1);
		write(fd_logger,msg1,len1);
	}
	if(puntos1>=3 || puntos2 >=3)
	{
		exit(0);
	}
}
void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{

}
void CMundo::Init()
{
	signal(SIGPIPE, SIG_IGN);
	puntos1 = 0;
	puntos2 = 0;
	conexiones.reserve(10);
	nombres.reserve(10);
	
	fd_logger = open("fifo_tenis", O_WRONLY);
	
	char ip[] = "127.0.0.1"; //Cambiar por la IP de ifconfig al probar en parejas
	int puerto = 5000;
	if (servidor.InitServer(ip, puerto) == -1) {
		perror("Error al iniciar servidor");
		exit(1);
	}
	
	pthread_create(&thid_conexiones, NULL, hilo_conexiones, this);
	
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;
	jugador1.velocidad.y = 0;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;
	jugador2.velocidad.y = 0;
}
void CMundo::GestionaConexiones()
{
	while (1) {
		Socket nuevo_cliente = servidor.Accept();
		char nombre[100] = {0};
		if (nuevo_cliente.Receive(nombre, sizeof(nombre)) > 0) {
			std::cout << "Cliente conectado: " << nombre << std::endl;
			nombres.push_back(std::string(nombre));
			conexiones.push_back(nuevo_cliente);

			int indice = conexiones.size() - 1;
			ParamHilo* param = new ParamHilo{this, indice};
			pthread_t thid;
			pthread_create(&thid, NULL, hilo_comandos, param);
			pthread_detach(thid);
		}
	}
}
void CMundo::RecibeComandosJugador(int indice)
{
	while (1) {
		char cad[100] = {0};
		int n = conexiones[indice].Receive(cad, sizeof(cad));
		if (n <= 0) break;

		unsigned char key = cad[0];
		printf("Cliente %d (%s) pulso: %c\n", indice, nombres[indice].c_str(), key);
		
		if (indice == 0) {
			if (key == 'w') jugador1.velocidad.y = 4;
			if (key == 's') jugador1.velocidad.y = -4;
			// Si solo hay un cliente, permitimos mover tambien la raqueta 2 con o/l
			if (conexiones.size() == 1) {
				if (key == 'o') jugador2.velocidad.y = 4;
				if (key == 'l') jugador2.velocidad.y = -4;
			}
		} else if (indice == 1) {
			if (key == 'w' || key == 'o') jugador2.velocidad.y = 4;
			if (key == 's' || key == 'l') jugador2.velocidad.y = -4;
		}
	}
}
