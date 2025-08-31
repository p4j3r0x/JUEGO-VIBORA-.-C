ACCION viborita ES
AMBIENTE
	//CTES
	N=100;ALT=28;ANC=60;

	estructura_vibora=Registro
		x00,y00:entero;
		modx,mody:entero;
		imagen:caracter;
	FREG
	Viborita: arreglo de [N] de estructura_vibora; //????

	estructura_fruta=Registro
		x01,y01:entero;
	FREG
	Fruta:estructura_fruta;



	PROCEDIMIENTO mostrar_titulo() ES
		ESC("******************************");
		ESC("*    JUEGO DE LA VIBORITA    *");
		ESC("******************************");
		ESC("Controles:");
		ESC("  Flecha arriba: Mover arriba");
		ESC("  Flecha abajo: Mover abajo");
		ESC("  Flecha izquierda: Mover izquierda");
		ESC("  Flecha derecha: Mover derecha");
		establecerColor(RESET);
		ESC("Presiona cualquier tecla para comenzar...");
		getch(); //FUNCION EXTERNA PERMITE AL USUARIO CONTINUAR DESPUES DE PRESIONAR UNA TECLA
	FPROCEDIMIENTO

	PROCEDIMIENTO inicio(:puntero a NODO;,y:caracter; ) ES	
		AMBIENTE
			i1:entero;
		FAMBIENTE
		PROCESO
			vibora[0].x:=15;
			vibora[0].y:=15;
			