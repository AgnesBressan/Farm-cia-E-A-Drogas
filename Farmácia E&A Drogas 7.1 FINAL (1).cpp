/* TRABALHO DE FPD
	Agnes Bressan  - 01
	Eduardo Coutinho - 13 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <iostream>
#include <time.h>
#include <string.h>
#include <ctype.h>
struct estrut1
{
	int codigo;
	char nome[40];
	char funcao[30];
	int tipo;
	float preco;
	char fabricante[20];
	char generico;
	char reserva;
	struct estrut2
	{
		int dia, mes, ano;
	}validade;
	char excluido;//para a exclusão lógica
}info;
FILE *fp;

text_info vActual = {0, 0, 79, 24, WHITE, WHITE, C80, 25, 80, 1, 1};


//cabeçalho de funções
void desenhos ();



void textcolor(int newcolor)
{
   CONSOLE_SCREEN_BUFFER_INFO csbi;

   GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
   SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 
      (csbi.wAttributes & 0xf0) | newcolor);
   vActual.attribute = (csbi.wAttributes & 0xf0) | newcolor;
}

void textbackground(int newcolor)
{
   CONSOLE_SCREEN_BUFFER_INFO csbi;

   GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
   SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 
      (csbi.wAttributes & 0x0f) | (newcolor << 4));
   vActual.attribute = (csbi.wAttributes & 0x0f) | (newcolor << 4);
}
void cursor (int x) 
{ // mostra ou não o cursor do prompt
	switch (x) {
		case 0: {//ocultar cursor
			CONSOLE_CURSOR_INFO cursor = {1, FALSE};
			SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
			break;
		}
		case 1: {//apresentar cursor
			CONSOLE_CURSOR_INFO cursor = {1, TRUE};
			SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
			break;
		}
	}
}

void gotoxy(int x, int y)
{
  COORD c;
  c.X = x - 1;
  c.Y = y - 1;
  SetConsoleCursorPosition (GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void mensagem(const char MENS[], int lin )
{
	long I;  
	div_t x;
	x = div( ( 80 - strlen( MENS ) ), 2 );
	gotoxy( x.quot, lin); printf("%s", MENS );
	fflush(stdin);
}
void aviso ()
{
	textcolor(BLACK);
	gotoxy(5,33);printf("TIPO:");
	gotoxy(5,35);printf("G:");
	gotoxy(5,37);printf("R:");
	gotoxy(10,33);printf("(1-Pilula 2-Gotas 3-xarope)");
	gotoxy(8,35);printf("Generico");
	gotoxy(8,37);printf("Reserva (Este remedio esta no estoque)");
	textcolor(2);
	gotoxy(48,33);printf("ESC:");
	gotoxy(48,35);printf("ENTER:");
	textcolor(2);
	gotoxy(57,33);printf("Voltar");
	gotoxy(54,35);printf(" Mudar de pagina");
}
void bordinha_2()
{
	int A;
	textcolor(8);
		for(A=3; A<=71; A++)
		{
			gotoxy(A,32);printf("%c",219); 
		}
		for(A=33; A<=38; A++)
		{
			gotoxy(3,A);printf("%c",219); 
		}
		for(A=33; A<=38; A++)
		{
			gotoxy(71,A);printf("%c",219); 
		}	
		for(A=3; A<=71; A++)
		{
			gotoxy(A,38);printf("%c",219); 
		}
}
void tabela()
{
	system("cls");
	textcolor(2);
	textcolor(12);
	gotoxy(2,4);  printf("___________________________________________________________________________________________________");
	gotoxy(2,5);  printf("| Cod  |     Nome      |     Funcao      | Tipo  | Preco |  Fabricante   |  G  |  R  |  Validade  |");
	gotoxy(2,6);  printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|____________|");    
    gotoxy(2,7);  printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,8);  printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,9);  printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,10); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,11); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,12); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,13); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,14); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,15); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,16); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,17); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,18); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,19); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,20); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,21); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,22); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,23); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,24); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,25); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,26); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,27); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,28); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    gotoxy(2,29); printf("|      |               |                 |       |       |               |     |     |            |");
    gotoxy(2,30); printf("|______|_______________|_________________|_______|_______|_______________|_____|_____|___/__/_____|");
    aviso();
    bordinha_2();
}
void pesquisa_tabela()
{
	textcolor(BLACK);
	fclose(fp);
	if((fp = fopen("Farmacia.bin","rb")) == NULL)
	{
		gotoxy(18,11);printf("ERRO, cadastro eh necessario");
		exit(1);
	}
	int lin=8;
	int r;
	int k=1;
	rewind(fp);
	while( !feof(fp) )
	{
		if(fread(&info, sizeof(info),1,fp) == 1 && info.excluido == 'n')
		{
			if (lin>30)
			{
				r=getche();
				if(r==27)
				{
					break;
				}
				lin=8;
				k++;
				tabela();
				gotoxy(80,35);printf("ULTIMA PAGINA");	
			}
			textcolor(2);
			gotoxy(4,2);printf("Pagina: %d",k);
			textcolor(BLACK);
			gotoxy(4,lin);printf("%d",info.codigo);
			gotoxy(11,lin);puts(info.nome);
			gotoxy(27,lin);puts(info.funcao);
			gotoxy(47,lin);printf("%d",info.tipo);
			gotoxy(53,lin);printf("%.2f",info.preco);
			gotoxy(63,lin);puts(info.fabricante);
			gotoxy(78,lin);printf("%c",info.generico);
			gotoxy(84,lin);printf("%c",info.reserva);
			gotoxy(89,lin);printf("%d",info.validade.dia);
			gotoxy(92,lin);printf("%d",info.validade.mes);
			gotoxy(95,lin);printf("%d",info.validade.ano);
			lin+=2;
		}
	}
	if (r!=27)
		getch();
	fclose(fp);
	system("cls");
}
void bordinha()
{
	int A;
	textcolor(8);
		for(A=18; A<=55; A++)
		{
			gotoxy(A,8);printf("%c",219); 
		}
		for(A=8; A<=28; A++)
		{
			gotoxy(18,A);printf("%c",219); 
		}
		for(A=8; A<=28; A++)
		{
			gotoxy(55,A);printf("%c",219); 
		}	
		for(A=18; A<=55; A++)
		{
			gotoxy(A,28);printf("%c",219); 
		}
}
void mascara()
{
	bordinha();
	textcolor(12);
	gotoxy(22,10); printf("CODIGO:");
	gotoxy(22,12); printf("NOME:");
	gotoxy(22,14); printf("FUNCAO:");
	gotoxy(22,16); printf("TIPO:");
	gotoxy(22,18); printf("PRECO:");
	gotoxy(22,20); printf("FABRICANTE:");
	gotoxy(22,22); printf("GENERICO:");
	gotoxy(22,24); printf("RESERVA:");
	gotoxy(22,26); printf("DATA DE VALIDADE:");	
}
void abrir_arquivo(const char modo[])
{
	if((fp = fopen("Farmacia.bin", modo)) == NULL) 
	/* Abre arquivo binário para leitura e escrita */
	{
		gotoxy(35,35);printf("Erro na abertura do arquivo");
	    exit(1);
	}	
}
void pesquisa_nome()
{
	fclose(fp);
	abrir_arquivo("rb");
	char aux_esc;
	char aux_nome[42];
	int tam=0;
	bool temalgo  = false;
	int x=8;
	tabela();
	textcolor(2);
	gotoxy(44,2);printf("Consulta NOME");
	textcolor(2);
	gotoxy(48,33);printf("DIGITE O:");
	textcolor(BLACK);
	cursor(1);
	gotoxy(4,3);printf("Nome que deseja pesquisar:");
	textcolor(BLACK);
	cursor(1);
	do
	{
		temalgo = false;
		x=8;
		do
		{
			fflush(stdin);
			int tamanho_nome;	
			do{
				textcolor(BLACK);
				gotoxy(30,3);gets(aux_nome);
				tamanho_nome=strlen(aux_nome);
			}while(tamanho_nome==0);	
			x=8;
			tabela();
			textcolor(2);
			gotoxy(44,2);printf("Consulta NOME");
			textcolor(2);
			gotoxy(48,33);printf("DIGITE O:");
			textcolor(BLACK);
			gotoxy(4,3);printf("Nome que deseja pesquisar:");
			textcolor(RED);
			textcolor(BLACK);
			cursor(1);
			tam=strlen(aux_nome);
			if(tam == 1)
			{
				if(aux_nome[0] == '0')
				{
					cursor(0);
					return;
				}
		
			}
			rewind(fp);
			while(!feof(fp))
			{
				while((fread( &info,sizeof(info),1,fp) == 1))
				{	
					if(strstr(strupr(info.nome), strupr(aux_nome)) != NULL && info.excluido=='n')
					{
						temalgo = true;
						
						if(x < 30)
						{
							gotoxy(4,x);printf("%d",info.codigo);
							gotoxy(11,x);puts(info.nome);
							gotoxy(27,x);puts(info.funcao);
							gotoxy(47,x);printf("%d",info.tipo);
							gotoxy(53,x);printf("%.2f",info.preco);
							gotoxy(63,x);puts(info.fabricante);
							gotoxy(78,x);printf("%c",info.generico);
							gotoxy(84,x);printf("%c",info.reserva);
							gotoxy(89,x);printf("%d",info.validade.dia);
							gotoxy(92,x);printf("%d",info.validade.mes);
							gotoxy(95,x);printf("%d",info.validade.ano);
							x+=2;
						}	
					}
				}
				
				if(!temalgo)
				{
					gotoxy(50,40);printf("Nome nao cadastrado");
					cursor(0);
					getch();
					gotoxy(30,3);printf("                ");
					gotoxy(50,40);printf("                    ");
					cursor(1);
				}
			}
				
		}while(true);	
	}while(true);
	system("cls");
	fclose(fp);
}
void pesquisa_tipo()
{
	fclose(fp);
	int k=1;
	char r;
	int cont=0;
	tabela();
	textcolor(2);
	gotoxy(44,2);printf("Consulta TIPO");
	textcolor(2);
	gotoxy(48,33);printf("DIGITE O:");
	if((fp = fopen("Farmacia.bin","rb")) == NULL) 
	{
		gotoxy(18,11);printf("Erro na abertura do arquivo.");
		getch();
	    return;		
	}
	else
	{
		if(feof(fp))
		{
			gotoxy(18,34);printf("O arquivo n%co tem dados cadastrados. Aperte qualquer tecla para cadastrar algo.", 198);
			getch();
		    return;
		}
	}
do
{
	int lin=8;
	rewind(fp);
	cursor(1);
	char tipo[2];
	int num;
	textcolor(2);	
	cursor(1);  
	fflush(stdin);
	int Fx=0;
	gotoxy(4,3);printf("Tipo de remedio que deseja pesquisar:");
	gotoxy(41,3);gets(tipo);
	if(tipo[0]=='\0')
	{
		continue;	
	}
	int tam=strlen(tipo);
	for(int i=0;i<tam;i++)
	{
		if(tipo[i]>='a' && tipo[i] <='z' && tipo[i] <= 'z')
		{
			Fx++;
		}
	}
	if(Fx>=1)
	{
		gotoxy(32,40);printf("Digite somente valores numericos (Aperte Enter)");
		getch();
		gotoxy(32,40);printf("                                                 ");
		gotoxy(41,3);printf("           ");
		continue;
	}
	else
	{
	 	num = atoi(tipo);
	 	if(num == 0)
	 	{
			return;
		}
		if(num<1 || num>3)
		{
			gotoxy(32,40);printf("<<Valor Invalido, Redigite>>");
			cursor(0);
			getch();
			gotoxy(32,40);printf("                            ");
			gotoxy(41,3);printf("         ");
			continue;
		}
	}
	tabela();
	gotoxy(44,2);printf("Consulta TIPO");
	textcolor(2);
	gotoxy(48,33);printf("DIGITE O:");
	gotoxy(4,2); printf("          ");
	while( !feof(fp) )
	{
		if(fread(&info, sizeof(info), 1, fp) == 1)  
		{
			if (info.excluido=='n')
			{		
				if	(lin>30)
				{
					continue;
				}
				if (info.tipo==num)
				{
					textcolor(BLACK);
					gotoxy(4,lin);printf("%d",info.codigo);
					gotoxy(11,lin);puts(info.nome);
					gotoxy(27,lin);puts(info.funcao);
					gotoxy(47,lin);printf("%d",info.tipo);
					gotoxy(53,lin);printf("%.2f",info.preco);
					gotoxy(63,lin);puts(info.fabricante);
					gotoxy(78,lin);printf("%c",info.generico);
					gotoxy(84,lin);printf("%c",info.reserva);
					gotoxy(89,lin);printf("%d",info.validade.dia);
					gotoxy(92,lin);printf("%d",info.validade.mes);
					gotoxy(95,lin);printf("%d",info.validade.ano);
					lin+=2;	
				}
			}
		}		
	}
}while(true);
	getch();
	fclose(fp);	
	system("cls");
}
void pesquisa_codigo ()
{	
	cursor(0);
	char sair=0;
	fflush(stdin);
	char aux_codigo[7];
	int aux,aux2;
	int F,Fx;
	do{
		int c;
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(c=2; c<=99; c++)
		{
			gotoxy(c,1);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(c=2; c<=39; c++)
		{
			gotoxy(100,c);printf("%c",219); //direito
		}
		gotoxy(100,39);printf("%c",219); //canto inferior direito
		for(c=99; c>=2; c--)
		{
			gotoxy(c,39);printf("%c",219); //baixo
		}
		gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
		for(c=38; c>=2; c--)
		{
			gotoxy(1,c);printf("%c",219); //esquerda 
		}
		cursor(1);
		Fx=0;
		textcolor(2);
		gotoxy(15,5);printf("Codigo referente a sua pesquisa:");
		textcolor(BLACK);
		do{
		Fx=0;
		gotoxy(35,34);printf("Digite 0 no codigo para voltar");
		gotoxy(47,5);gets(aux_codigo);
		gotoxy(35,34);printf("                              ");
		int tam=strlen(aux_codigo);
		for(int i=0;i<tam;i++)
		{
			if(aux_codigo[i]>='a' && aux_codigo[i] <='z' && aux_codigo[i] <= 'z')
			{
				Fx++;
			}
		}
		if(Fx>=1)
		{
			gotoxy(15,34);printf("Digite somente valores numericos (Aperte Enter)");
			getch();
			gotoxy(15,34);printf("                                                 ");
			gotoxy(47,5);printf("           ");
		}
		}while(Fx>=1);
		aux2=atoi(aux_codigo);
		if(aux2 == 0)
			return;
		F=0;	
		rewind(fp);
	    while( fread( &info,sizeof(info),1,fp) == 1 )
		{
			cursor(0);
			if(aux2 == info.codigo && info.excluido=='n')
			{
				F = 1;
				mascara();
				textcolor(BLACK);
				gotoxy(30,10);printf("%d",info.codigo);
				gotoxy(28,12);printf("%s",info.nome);
				gotoxy(30,14);printf("%s",info.funcao);
				gotoxy(28,16);printf("%d",info.tipo);	
				gotoxy(29,18);printf("%.2f",info.preco);
				gotoxy(34,20);printf("%s",info.fabricante);
				gotoxy(32,22);printf("%c",info.generico);
				gotoxy(31,24);printf("%c",info.reserva);
				gotoxy(40,26);printf("%d",info.validade.dia);
				gotoxy(42,26);printf("/%d",info.validade.mes);
				gotoxy(45,26);printf("/%d",info.validade.ano);
			}	
		}
		
	    if ( F == 0 )
		{													
			fflush(stdin);
			gotoxy(15,6);printf("                                                     ");
			gotoxy(15,34);printf("****** C¢digo nao cadastrado ! ******", 22);
			gotoxy(15,35);printf("Pressione qualque tecla para redigitar.");
			getch();
			gotoxy(15,34);printf("                                          ");
			gotoxy(15,35);printf("                                          ");
			gotoxy(47,5);printf("           ");	
			cursor(1);
			continue;
		}
		cursor(1);
		textcolor(BLACK);
		gotoxy(20,34); printf("Deseja pesquisar outro codigo? (S/N):");		
		do{
			gotoxy(57,34);scanf("%c",&sair);
			if(sair!= 'S' && sair!= 's'&& sair!= 'N' && sair!= 'n')
			{
				cursor(0);
				gotoxy(30,36);printf("<<Apenas S ou N>>");
				fflush(stdin);
				cursor(1);
				getch();
				gotoxy(57,34);printf("        ");
				gotoxy(30,36);printf("                  ");
			}
		}while(sair!= 'S' && sair!= 's' && sair!= 'N' && sair!= 'n');
		if(sair=='S' || sair=='s')
		{
			cursor(0);	
			system("cls");
			pesquisa_codigo();	
			break;
		}
		if(sair=='N' || sair=='n')
		{
			break;
		}
	}while( true );
}
void remedio()
{
	int y=3;
	int x=43;
	int A;
	textcolor(BLACK);
	for(int j=x-4;j<=x+11;j++)
		{
			gotoxy(j,y);printf("%c",219);
			gotoxy(j,y+1);printf("%c",219);
			gotoxy(j,y+2);printf("%c",219);
		}
	textcolor(9);
	for(int j=x-2;j<=x+9;j++)
		{
			gotoxy(j,y+3);printf("%c",219);
			gotoxy(j,y+4);printf("%c",219);
			gotoxy(j,y+5);printf("%c",219);
		}
	for(int i=y+4;i<=y+14;i++)
		{
			for(int j=x-7;j<=x+14;j++)
			{
				gotoxy(j,i);printf("%c",219);
			}
		}
	textcolor(WHITE);
	for(int i=y+6;i<=y+13;i++)
		{
			for(int j=x-6;j<=x+13;j++)
			{
				gotoxy(j,i);printf("%c",219);
			}
		}
	textcolor(12);
	for(int i=y+7;i<=y+12;i++)
		{
			for(int j=x+1;j<=x+6;j++)
			{
				gotoxy(j,i);printf("%c",219);
			}
		}
	for(int j=x-4;j<=x+11;j++)
		{
			gotoxy(j,y+9);printf("%c",219);
			gotoxy(j,y+10);printf("%c",219);
		}
	textcolor(8);
		for(A=25; A<=71; A++)
		{
			gotoxy(A,21);printf("%c",219); 
		}
		for(A=21; A<=34; A++)
		{
			gotoxy(25,A);printf("%c",219); 
		}
		for(A=21; A<=34; A++)
		{
			gotoxy(71,A);printf("%c",219); 
		}	
		for(A=26; A<=71; A++)
		{
			gotoxy(A,34);printf("%c",219); 
		}
}
void tela_dados2(const char parte[30])
{
	char c;
	int a=24;
	int y=3;
	int x=43;
	int A;
	system("cls");
	cursor(0);
	textbackground(WHITE);
	system("cls");
	remedio();
	textcolor(BLACK);
	int sair;
	do
	{
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(A=2; A<=99; A++)
		{
			gotoxy(A,1);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(A=2; A<=39; A++)
		{
			gotoxy(100,A);printf("%c",219); //direito
		}
		gotoxy(100,39);printf("%c",219); //canto inferior direito
		for(A=99; A>=2; A--)
		{
			gotoxy(A,39);printf("%c",219); //baixo
		}
		gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
		for(A=38; A>=2; A--)
		{
			gotoxy(1,A);printf("%c",219); //esquerda 
		}
		sair=1;
		textcolor(BLACK);
		cursor(0);
		textcolor(12);
		textcolor(BLACK);
		gotoxy(39,24);printf("Pesquisa por c%cdigo",162);
		gotoxy(39,26);printf("Pesquisa por nome");
		gotoxy(39,28);printf("Pesquisa por tipo");
		gotoxy(39,30);printf("Tabela Geral");
		gotoxy(39,32);printf("Voltar");
		gotoxy(37,a); printf("%c", 62);//62 é o caractere '>'
		c=getch();
		gotoxy(38,a); printf(" ");
		switch(c)//movimento das setas
		{
			case 72 : //seta para cima
				gotoxy(37,a);printf(" ");
				a-=2;
				if(a<24)
				{
					a=32;	
				}
				gotoxy(37,a); printf("%c", 62);
				break;
			case 80 : //seta para baixo
				gotoxy(37,a);printf(" ");
				a+=2;
				if(a>32)
				{
					a=24;
				}
				gotoxy(37,a); printf("%c", 62);
				break;
		}
		textbackground(WHITE);
		switch(c)
		{
			case 13: 
				if(a==24)
				{
					abrir_arquivo("rb");
					cursor(0);	
					system("cls");
					pesquisa_codigo();	
					system("cls");		
					remedio();	
				}
				else
				if(a==26)
				{
					abrir_arquivo("rb");
					cursor(0);
					system("cls");
					pesquisa_nome();
					system("cls");		
					remedio();	
				}
				else
				if(a==28)
				{
					abrir_arquivo("rb");
					cursor(0);	
					system("cls");
					pesquisa_tipo();	
					system("cls");	
					remedio();			
				}
				else
				if(a==30)
				{
					cursor(0);
					tabela();
					textcolor(2);
					gotoxy(44,2);printf("Consulta GERAL");
					pesquisa_tabela();
					system("cls");		
					remedio();		
				}
				else
				if(a==32)
				{
					sair=0;
				}
		}
	}while(sair!=0);
	return;
}
int consis_data1()
{
	char aux_dia[3];
	int aux,aux2;
	cursor(1);
	int Ab;
		do{
			Ab=0;
			rewind(fp);
			gotoxy(76,25); gets(aux_dia);
			int tam1=strlen(aux_dia);
			for(int i=0;i<tam1;i++)
			{
				if(aux_dia[i]>='a' && aux_dia[i] <='z' && aux_dia[i] <= 'z')
				{
					Ab++;
				}
			}
			if(Ab>=1)
			{
				gotoxy(44,28);printf("Digite somente valores numerico (Aperte Enter)");
				getch();
				gotoxy(76,25);printf("  ");
				gotoxy(44,28);printf("                                              ");
			}
		}while(Ab>=1);
		aux=atoi(aux_dia);
		return aux;
}
int consis_data2()
{
	char aux_mes[3];
	int aux,aux2;
	cursor(1);
	int Ab;
	do{
		gotoxy(32,20);printf("               ");
		Ab=0;
		rewind(fp);
		gotoxy(79,25); gets(aux_mes);
		int tam1=strlen(aux_mes);
		for(int i=0;i<tam1;i++)
		{
			if(aux_mes[i]>='a' && aux_mes[i] <='z' && aux_mes[i] <= 'z')
			{
				Ab++;
			}
		}
		if(Ab>=1)
		{
			gotoxy(44,28);printf("Digite somente valores numerico (Aperte Enter)");
			getch();
			gotoxy(44,28);printf("                                              ");
			gotoxy(79,25);printf("  ");
		}
	}while(Ab>=1);
	aux=atoi(aux_mes);
	return aux;
}
int consis_data3()
{
	char aux_ano[5];
	int aux,aux2;
	cursor(1);
	int Ab;
	do{
		gotoxy(29,20);printf("               ");
		Ab=0;
		rewind(fp);
		gotoxy(82,25); gets(aux_ano);
		int tam1=strlen(aux_ano);
		for(int i=0;i<tam1;i++)
		{
			if(aux_ano[i]>='a' && aux_ano[i] <='z' && aux_ano[i] <= 'z')
			{
				Ab++;
			}
		}
		if(Ab>=1)
		{
			gotoxy(44,28);printf("Digite somente valores numerico (Aperte Enter)");
			getch();
			gotoxy(44,28);printf("                                              ");
			gotoxy(82,25);printf("    ");
		}
	}while(Ab>=1);
	aux=atoi(aux_ano);
	return aux;
}
int checar_chave_primaria()
{
	char aux_codigo[7];
	int aux,aux2;
	cursor(1);
	int F,Fx;
	do{
		gotoxy(26,21);printf("               ");
		F=0;
		Fx=0;
		rewind(fp);
		gotoxy(26,21); gets(aux_codigo);
		int tam=strlen(aux_codigo);
		for(int i=0;i<tam;i++)
		{
			if(aux_codigo[i]>='a' && aux_codigo[i] <='z' && aux_codigo[i] <= 'z')
			{
				Fx++;
			}
			else;
		}
	    while( fread( &info,sizeof(info),1,fp) == 1 )
		{
			aux2=atoi(aux_codigo);
			if(aux2 == info.codigo)
			{
				F = 1;
			}		
		}
		
	    if ( F == 1 )
		{													
			fflush(stdin);
			gotoxy(35,35);printf("                                               ");
			gotoxy(35,35);printf("****** C¢digo ja cadastrado ! ******", 22);
			gotoxy(35,36);printf("Pressione qualque tecla para redigitar.");
			getch();
			gotoxy(35,35);printf("                                    ");
			gotoxy(35,36);printf("                                       ");
		}
		if(Fx>=1)
		{
			gotoxy(35,35);printf("                                               ");
			gotoxy(35,35);printf("Digite somente valores numerico (Aperte Enter)");
			getch();
			gotoxy(35,35);printf("                                              ");
		}

	}while( F == 1  || Fx>=1);
	aux=atoi(aux_codigo);
	return aux;
}
void tipo()
{
	char digito2[3]={'1','2','3'};
	int t1=0;
	int t2=0;
	int tamanho_tipo;			
	fflush(stdin);
	int flag_digito2;
	char tipo[3];
	do{
		gotoxy(24,27);printf("           ");
		gotoxy(35,35);printf("                                 ");
		gotoxy(50,32);printf("                              ");
		gotoxy(50,30);printf("(1-Pilula 2-Gotas 3-xarope)");
		gotoxy(24,27);gets(tipo);
		int tamanho_tipo=strlen(tipo);
		for(t1=0; t1<tamanho_tipo; t1++)
		{
			flag_digito2=1;
			for(t2=0; t2<11; t2++)
			{
				if(tipo[t1] == digito2[t2])
				{
					flag_digito2=0;
					break;	
				}
			}
			if ( flag_digito2==1 )
			{
				gotoxy(35,35);printf("<<Valor Invalido, Redigite>>");
				getch();
				break;
			}
		}
		if(tamanho_tipo==0)
		{
			gotoxy(35,35);printf("<<Valor Invalido, Redigite>>");
			getch();
			flag_digito2=1;		
		}			
	}while( flag_digito2==1 );
	info.tipo=atoi(tipo);
	gotoxy(24,27);
	if(info.tipo==1)
		printf("Pilula");
	else if(info.tipo==2)
		printf("Gotas", 161);
	else if (info.tipo==3)
		printf("xarope", 161);
	gotoxy(35,35);printf("                                     ");
	gotoxy(50,30);printf("                              ");
	fflush(stdin);
}
void pesquisa_geral()
{
	char sair1;
	tela_dados2("Pesquisa");
	textcolor(0);
	abrir_arquivo("rb");
}
void salvar_dados()
{
	char conf;
	cursor(0);
	gotoxy(44,29);printf("    Confirma os dados para gravacao ? (S/N):");
	cursor(1);
	do
	{
		gotoxy(88,29); conf = getche();
		if(conf!= 'S' && conf!= 's'&& conf!= 'N' && conf!= 'n')
		{
			gotoxy(44,30);printf("    <<Apenas S ou N>>");
			fflush(stdin);
			getch();
			gotoxy(44,30);printf("                  ");
		}
   	}while( conf != 's' && conf != 'S' && conf != 'n' && conf != 'N' );
   	cursor(0);
   	gotoxy(44,29);printf("                                              ");
	if( conf == 's' || conf == 'S' )
   	{
		if(fwrite(&info, sizeof(info), 1, fp) != 1) /* Escreve a estrutura no arquivo */
		{
	   		 gotoxy(35,35);printf("<<Erro na escrita do arquivo>>");
		}
		else
		{
			fflush( fp );//descarrega o buffer no disco
			gotoxy(44,29);printf("        <<Dados salvos com sucesso!>>");
			gotoxy(47,30);printf("<<Aperte qualquer tecla para continuar>>");
		}
		getch();
	}
	gotoxy(44,27);printf("                                          ");
	gotoxy(35,35);printf("                               ");
	gotoxy(44,29);printf("                                     ");
	gotoxy(44,30);printf("                                            ");
}
void tela_dados(const char parte[30])
{
	int A;
	system("cls");
	textbackground(WHITE);
	system("cls");
	fflush(stdin);
		int y=7;
		int x=43;
		int c;
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(c=2; c<=99; c++)
		{
			gotoxy(c,1);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(c=2; c<=39; c++)
		{
			gotoxy(100,c);printf("%c",219); //direito
		}
		gotoxy(100,39);printf("%c",219); //canto inferior direito
		for(c=99; c>=2; c--)
		{
			gotoxy(c,39);printf("%c",219); //baixo
		}
		gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
		for(c=38; c>=2; c--)
		{
			gotoxy(1,c);printf("%c",219); //esquerda 
		}
	textcolor(12);		
	gotoxy(42,17);printf(" CADASTRO - %s",parte);
	textcolor(BLACK);
	gotoxy(18,21);printf("C%cdigo: ",162);	
	gotoxy(18,23);printf("Nome: ");
	gotoxy(18,25);printf("Fun%c%co: ",135,198);
	gotoxy(18,27);printf("Tipo: ");
	gotoxy(18,29);printf("Pre%co: ",135);
	gotoxy(18,31);printf("Fabricante: ");
	gotoxy(59,21);printf("Gen%crico (S/N): ",130);
	gotoxy(59,23);printf("Reserva (S/N): ");
	gotoxy(59,25);printf("Data de validade:  /  /    ");
	gotoxy(76,25);printf("**");
	gotoxy(79,25);printf("**");
	gotoxy(82,25);printf("****");
}
void tela_dados_alt(const char parte[30])
{
		int A;
		system("cls");
		textbackground(WHITE);
		system("cls");
		fflush(stdin);
		int y=7;
		int x=43;
		int c;
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(c=2; c<=99; c++)
		{
			gotoxy(c,1);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(c=2; c<=39; c++)
		{
			gotoxy(100,c);printf("%c",219); //direito
		}
		gotoxy(100,39);printf("%c",219); //canto inferior direito
		for(c=99; c>=2; c--)
		{
			gotoxy(c,39);printf("%c",219); //baixo
		}
		gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
		for(c=38; c>=2; c--)
		{
			gotoxy(1,c);printf("%c",219); //esquerda 
		}
		gotoxy(50,3);printf("%s",parte);
		mascara();
}
void digitar_dados_alt ()
{
	textcolor(BLACK);
	cursor(1);
	char aux_dia[3],aux_mes[3],aux_ano[5];
	char aux_tipo[3];
	char digito2[4]={'1','2','3','/0'};
	fflush(stdin);
	gotoxy(28,12);gets(info.nome);
	fflush(stdin);
	gotoxy(30,14);gets(info.funcao);
	fflush(stdin);	
	int tamanho_tipo;
	fflush(stdin);
	int t1=0;
	fflush(stdin);
	int t2=0;
	fflush(stdin);
	int flag_digito2;
	gotoxy(62,16);printf("(1-Pilula 2-Gotas 3-xarope)");
	do
	{
		gotoxy(28,16);gets(aux_tipo);
		int tamanho_tipo=strlen(aux_tipo);
		for(t1=0; t1<tamanho_tipo; t1++)
		{
			flag_digito2=1;
			for(t2=0; t2<3; t2++)
			{
				if(aux_tipo[t1] == digito2[t2])
				{
					flag_digito2=0;
					break;	
				}
			}
			if ( flag_digito2==1 )
			{
				gotoxy(35,32);printf("<<Valor Invalido, Redigite>>");
				getch();
				gotoxy(28,16);printf("                 ");
				break;
			}
		}			
	}while( flag_digito2==1 );
	gotoxy(58,19);printf("                           ");
	gotoxy(62,16);printf("                              ");	
	char digito[13]={'0','1','2','3','4','5','6','7','8','9','.',',','/0'};
	int p1=0;
	int p2=0;
	fflush(stdin);
	int tamanho_preco;			
	fflush(stdin);
	int flag_digito;
	char aux_preco[20];
	do{
		gotoxy(29,18);gets(aux_preco);
		int tamanho_preco=strlen(aux_preco);
		for(p1=0; p1<tamanho_preco; p1++)
		{
			flag_digito=1;
			for(p2=0; p2<11; p2++)
			{
				if(aux_preco[p1] == digito[p2])
				{
					flag_digito=0;
					break;	
				}
			}
				if ( flag_digito==1 )
				{
					gotoxy(35,32);printf("<<Valor Invalido, Redigite>>");
					getch();
					gotoxy(29,18);printf("                 ");
					break;
				}
		}			
	}while( flag_digito==1 );
	gotoxy(35,32);printf("                                     ");
	fflush(stdin);
	gotoxy(34,20);gets(info.fabricante);
	do{
			fflush(stdin);
			gotoxy(32,22);info.generico=getche();
			if(info.generico!= 'S' && info.generico!= 's' && info.generico!= 'N' && info.generico!= 'n' && info.generico!='\r')
			{
				gotoxy(35,35);printf("<<Apenas S ou N>>");
				fflush(stdin);
				getch();
				gotoxy(79,21);printf("        ");
				gotoxy(35,35);printf("                  ");
			}
			else
				break;
	}while(info.generico!= 'S' && info.generico!= 's' && info.generico!= 'N' && info.generico!= 'n' && info.generico!='\r');
	fflush(stdin);
	do{		
			fflush(stdin);
			gotoxy(31,24);info.reserva=getche();
			if(info.reserva!= 'S' && info.reserva!= 's'&& info.reserva!= 'N' && info.reserva!= 'n' && info.reserva!= '\r')
			{
				gotoxy(35,35);printf("<<Apenas S ou N>>");
				fflush(stdin);
				getch();
				gotoxy(79,23);printf("        ");
				gotoxy(35,35);printf("                  ");
			}
	}while(info.reserva!= 'S' && info.reserva!= 's' && info.reserva!= 'N' && info.reserva!= 'n' && info.reserva!= '\r');
	fflush(stdin);//scanf("%c",&info.reserva);
	gotoxy(40,26);gets(aux_dia);
	if(aux_dia[0] != '\0')
	{
		int dia = atoi(aux_dia);
		while(dia>31 || dia<1)
				{
					if(dia>31 ||dia<1)
					{
						gotoxy(35,35);printf("<<Dia invalido! Digite novamente:>>");
						gotoxy(40,26);printf("  ");
						gotoxy(40,26);gets(aux_dia);
						gotoxy(35,35);printf("                                    ");
						dia = atoi(aux_dia);
					}
				}
	}
	fflush(stdin);
	gotoxy(43,26);gets(aux_mes);
	if(aux_mes[0] != '\0')
	{
		int mes = atoi(aux_mes);
		while(mes>12 || mes<1)
			{
				if(mes>12 || mes<1)
				{
					mes = 10;
					gotoxy(35,35);printf("<<Mes invalido! Digite novamente:>>");
					gotoxy(43,26);printf("  ");
					gotoxy(43,26);gets(aux_mes);
					gotoxy(35,35);printf("                                    ");
					int mes = atoi(aux_mes);
				}
			}
	}
	fflush(stdin);
	gotoxy(35,35);printf("<<Aviso: Digite um ano pra cima de 2019>>");
	gotoxy(46,26);gets(aux_ano);
	gotoxy(35,35);printf("                                              ");
	if(aux_ano[0] != '\0')
	{
		int ano = atoi(aux_ano);
			while(ano<2019)
			{
				if(ano<2019)
				{
					ano=2019;
					gotoxy(35,35);printf("<<Ano invalido! Digite novamente:>>");
					gotoxy(46,26);printf("    ");
					gotoxy(35,36);printf("<<Aviso: Digite um ano pra cima de 2019>>");
					gotoxy(46,26);gets(aux_ano);
					gotoxy(35,35);printf("                                    ");
					gotoxy(35,36);printf("                                          ");
					int ano = atoi(aux_ano);
				}
			}
	}
	fflush(stdin);	
	info.tipo = atoi(aux_tipo);
	info.preco = atof(aux_preco);
	info.validade.dia = atoi(aux_dia);//transforma de char para int
	info.validade.mes = atoi(aux_mes);//biblioteca <stdlib.h>
	info.validade.ano = atoi(aux_ano);
}
void alterar_dados()
{
	system("cls");
	estrut1 info_aux; //cria uma estrutura auxiliar
	int aux_codigo,F;
	long fposicao;
	char sair1;
	int sair2;
	char conf;
	char aux_codigoc[7];
	cursor(1);
	int Fx;
    do{
    	tela_dados_alt("ALTERACAO");
		cursor(1);
		gotoxy(15,35);printf("Pressione o enter ou digite 0 para sair da Altera%c%co",135,198);
		textcolor(BLACK);
    	gotoxy(15,5); printf("Digite o codigo a ser alterado: ");
 		F=0;
 		sair2=0;
		do{
			gotoxy(47,5);printf("            ");
			Fx=0;
			gotoxy(47,5); gets(aux_codigoc);
			int tamc=strlen(aux_codigoc);
			for(int i=0;i<tamc;i++)
			{
				if(aux_codigoc[i]>='a' && aux_codigoc[i] <='z' && aux_codigoc[i] <= 'z')
				{
					Fx++;
				}
			}
		}while(Fx>=1);
		aux_codigo=atoi(aux_codigoc);
		if(aux_codigo == 0)
		{
		   	return;
		}
		rewind(fp);
		int sair;
	 	do
		{
			fread( &info,sizeof(info),1,fp);
		 	gotoxy(15,35);printf("                                                     ");
			if ( info.codigo == aux_codigo && info.excluido=='n')//SOMENTE SE NÃO FOI EXCLUIDO	
			{
			 	do
				{
			 		F = 1;
			 		sair=0;
			 		gotoxy(15,32);printf("                                 ");
					gotoxy(18,30);printf("                                 ");	
					gotoxy(30,10);printf("           ");
					gotoxy(28,12);printf("                     ");
					gotoxy(30,14);printf("                     ");
					gotoxy(28,16);printf("       ");	
					gotoxy(29,18);printf("          ");
					gotoxy(34,20);printf("                   ");
					gotoxy(32,22);printf("    ");
					gotoxy(31,24);printf("    ");
					gotoxy(40,26);printf("   ");
					gotoxy(42,26);printf("    ");
					gotoxy(46,26);printf("     ");
			   		fposicao = ftell(fp);
			   		textcolor(BLACK);
			   		gotoxy(30,10);printf("%d",info.codigo);
					gotoxy(28,12);printf("%s",info.nome);
					gotoxy(30,14);printf("%s",info.funcao);
					gotoxy(28,16);printf("%d",info.tipo);	
					gotoxy(29,18);printf("%.2f",info.preco);
					gotoxy(34,20);printf("%s",info.fabricante);
					gotoxy(32,22);printf("%c",info.generico);
					gotoxy(31,24);printf("%c",info.reserva);
					gotoxy(40,26);printf("%d",info.validade.dia);
					gotoxy(42,26);printf("/%d",info.validade.mes);
					gotoxy(45,26);printf("/%d",info.validade.ano);
					info_aux=info; //guarda a posição do registro atual do arquivo
					digitar_dados_alt();
					if (info.nome[0] == '\x0')//checa se cada campo está vazio
						    strcpy(info.nome, info_aux.nome);
					if (info.funcao[0] == '\0')//pode usar '\0' ou '\x0'
						    strcpy(info.funcao, info_aux.funcao);
					if (info.tipo == 0)
						    info.tipo = info_aux.tipo;
					if (info.fabricante[0] == '\0')//pode usar '\0' ou '\x0'
						    strcpy(info.fabricante, info_aux.fabricante);
					if (iscntrl(info.generico))
						    info.generico = info_aux.generico;
					if (iscntrl(info.reserva))
						    info.reserva = info_aux.reserva;
					if (info.preco == 0)
						    info.preco = info_aux.preco;   
					if (info.validade.dia == 0)
						    info.validade.dia = info_aux.validade.dia;   
					if (info.validade.mes == 0)
						    info.validade.mes = info_aux.validade.mes;   
					if (info.validade.ano == 0)
						    info.validade.ano = info_aux.validade.ano;
					fflush(stdin);
					gotoxy(18,30); printf("Confirma altera%c%co? (S/N): ",135,198);
					fflush(stdin);
					do
	   				{
	    				gotoxy(45,30); conf = getche();
	   				}while( conf != 's' && conf != 'S' && conf != 'n' && conf != 'N' );
					if( conf == 's' || conf == 'S' )
					{
														   		//posiciona o ponteiro do arquivo no registro alterado
						fseek (fp,fposicao-(sizeof(info)),SEEK_SET);//em stdio.h
								/* fposicao-(sizeof(agenda) significa:
								   >> fposicao: contem a posição onde começa o próximo registro.
								   >> sizeof(agenda): contem o tamanho total em bytes do registro.
								   >> A subtração (-) entre eles significa reposicionar o ponteiro no 
								      início do registro anterior que é onde se deseja alterar.
								*/
								//SEEK_SET indica o início do arquivo
						fwrite (&info,sizeof(info),1,fp);
						fflush (fp);
						break;//salva os dados do registro atual numa estrutura auxiliar
					}
					else if(conf == 'n' || conf == 'N')
					{
						sair++;
					}
				}while(sair=1);
		 	}//if ( info.codigo...
		} while ((!F) && (!feof(fp)));
		if(F == 0)
		{
			gotoxy(15,30);printf("                                 ");
			gotoxy(18,30);printf("****** C¢digo nao encontrado ******");
			getch();
			gotoxy(47,5);printf("        ");
			gotoxy(18,30);printf("                                   ");
			continue;
		} 
		cursor(1);
		 //enquanto F for diferente de 1 e não for o fim do arquivo
		cursor(1);
		gotoxy(15,32);printf("Deseja sair da altera%c%co (s/n)?:",135,198);
		do{
			gotoxy(47,32);sair1 = getche();
		}while( conf != 's' && conf != 'S' && conf != 'n' && conf != 'N' );
		if(sair1=='s' || sair1=='S')
		{
			system("cls");
			return;
		}
	}while(true);
}
void pilulas()
{
	int A;
	textcolor(7);
	gotoxy(3,3);printf("                                     %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
	textcolor(12);
	gotoxy(48,3);printf("%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);
	gotoxy(3,4);printf("                                   %c%c        ",219,219);
	textcolor(12);
	gotoxy(48,4);printf(" %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219); 
	textcolor(7);                   
	gotoxy(3,5);printf("                                  %c            ",219);
	textcolor(12);  
	gotoxy(50,5);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);             
	gotoxy(3,6);printf("                                  %c            ",219);
	textcolor(12);     
	gotoxy(50,6);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7); 
	gotoxy(3,7);printf("                                   %c%c         ",219,219);
	textcolor(12);  
	gotoxy(49,7);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);
	gotoxy(3,8);printf("                                     %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(12);
	gotoxy(48,8);printf("%c%c%c%c%c%c%c",219,219,219,219,219,219);
	textcolor(7);
	gotoxy(36,9);printf("                %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
	textcolor(LIGHTBLUE);
	gotoxy(60,9);printf("%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);
	gotoxy(38,10);printf("	         %c%c",219,219);
	textcolor(LIGHTBLUE);
	gotoxy(59,10);printf("  %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219); 
	textcolor(7);                   
	gotoxy(37,11);printf("	        %c",219);
	textcolor(LIGHTBLUE);  
	gotoxy(60,11);printf("  %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);             
	gotoxy(37,12);printf("	        %c",219);
	textcolor(LIGHTBLUE);     
	gotoxy(60,12);printf("  %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7); 
	gotoxy(38,13);printf("	         %c%c",219,219);
	textcolor(LIGHTBLUE);  
	gotoxy(60,13);printf(" %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(7);
	gotoxy(36,14);printf("                %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219);
	textcolor(LIGHTBLUE);
	gotoxy(60,14);printf("%c%c%c%c%c%c%c",219,219,219,219,219,219);
	textcolor(8);
		for(A=13; A<=92; A++)//LINHA HORIZONTAL CIMA
		{
			gotoxy(A,19);printf("%c",219); 
		}
		for(A=19; A<=33; A++)//LINHA VERTICAL ESQUERDA
		{
			gotoxy(13,A);printf("%c",219); 
		}
		for(A=19; A<=33; A++)//LINHA VERTICAL DIREITA
		{
			gotoxy(92,A);printf("%c",219); 
		}	
		for(A=13; A<=92; A++)
		{
			gotoxy(A,33);printf("%c",219); 
		}
}
void digitar_dados()
{
	char sair1;
	char sair2;
	char vazio = '\r';
	do{		
		tela_dados("Remedios ");
		pilulas();
		textcolor(0);
		//abrir_arquivo("ab+");
		gotoxy(35,35);printf("<<Digite 0 na op%c%co c¢digo caso queira voltar>>",135,198);
		info.codigo = checar_chave_primaria();
		gotoxy(35,35);printf("                                                 ");
		if (info.codigo==0)
		{
			return;
		}
		else
		{
			char digito[12]={'0','1','2','3','4','5','6','7','8','9','.',','};
			int p1=0;
			int p2=0;
			fflush(stdin);
			int tamanho_nome;	
				do{
					gotoxy(24,23);gets(info.nome);
					tamanho_nome=strlen(info.nome);
				}while(tamanho_nome==0);	
			int tamanho_funcao;
				do{
					gotoxy(26,25);gets(info.funcao);
					tamanho_funcao=strlen(info.funcao);
				}while(tamanho_funcao==0);
			tipo();
			int tamanho_preco;			
			fflush(stdin);
			int flag_digito;
			char preco[10];
				do{
					gotoxy(25,29);printf("                 ");
					gotoxy(35,35);printf("                                 ");
					gotoxy(25,29);gets(preco);
					int tamanho_preco=strlen(preco);
					for(p1=0; p1<tamanho_preco; p1++)
					{
						flag_digito=1;
						for(p2=0; p2<11; p2++)
						{
							if(preco[p1] == digito[p2])
							{
								flag_digito=0;
								break;	
							}
						}
						if ( flag_digito==1 )
						{
							gotoxy(35,35);printf("<<Valor Invalido, Redigite>>");
							getch();
							break;
						}
					}
					if(tamanho_preco==0)
					{
						gotoxy(35,35);printf("<<Valor Invalido, Redigite>>");
						getch();
						flag_digito=1;		
					}			
				}while( flag_digito==1 );
			info.preco=atof(preco);
			gotoxy(35,35);printf("                                     ");
			fflush(stdin);
			int tamanho_fabri;	
				do{
					gotoxy(30,31);gets(info.fabricante);
					tamanho_fabri=strlen(info.fabricante);
				}while(tamanho_fabri==0);
				do{
					gotoxy(75,21);scanf("%c", &info.generico);
					if(info.generico!= 'S' && info.generico!= 's'&& info.generico!= 'N' && info.generico!= 'n')
					{
						gotoxy(35,35);printf("<<Apenas S ou N>>");
						fflush(stdin);
						getch();
						gotoxy(75,21);printf("        ");
						gotoxy(35,35);printf("                  ");
					}
				}while(info.generico!= 'S' && info.generico!= 's' && info.generico!= 'N' && info.generico!= 'n');
				fflush(stdin);
				do{
					gotoxy(74,23);scanf("%c",&info.reserva);
					if(info.reserva!= 'S' && info.reserva!= 's'&& info.reserva!= 'N' && info.reserva!= 'n')
					{
						gotoxy(35,35);printf("<<Apenas S ou N>>");
						fflush(stdin);
						getch();
						gotoxy(74,23);printf("        ");
						gotoxy(35,35);printf("                  ");
					}
				}while(info.reserva!= 'S' && info.reserva!= 's' && info.reserva!= 'N' && info.reserva!= 'n');
				fflush(stdin);
			info.validade.dia = consis_data1();
			while(info.validade.dia>31 || info.validade.dia<1)
			{
				if(info.validade.dia>31 || info.validade.dia<1)
				{
					gotoxy(35,35);printf("<<Dia invalido! Digite novamente:>>");
					gotoxy(76,25);printf("  ");
					gotoxy(76,25);scanf("%d",&info.validade.dia);
					gotoxy(35,35);printf("                                    ");
				}
			}
			fflush(stdin);
			info.validade.mes = consis_data2();
			while(info.validade.mes>12 || info.validade.mes<1)
			{
				if(info.validade.mes>12 || info.validade.mes<1)
				{
					gotoxy(35,35);printf("<<Mes invalido! Digite novamente:>>");
					gotoxy(79,25);printf("  ");
					gotoxy(79,25);scanf("%d",&info.validade.mes);
					gotoxy(35,35);printf("                                    ");
				}
			}
			fflush(stdin);
			gotoxy(35,35);printf("<<Aviso: Digite um ano pra cima de 2019>>");
			info.validade.ano = consis_data3();
			gotoxy(35,35);printf("                                              ");
			while(info.validade.ano<2019)
			{
				if(info.validade.ano<2019)
				{
					gotoxy(35,35);printf("<<Ano invalido! Digite novamente:>>");
					gotoxy(82,25);printf("    ");
					gotoxy(35,36);printf("<<Aviso: Digite um ano pra cima de 2019>>");
					gotoxy(82,25);scanf("%d",&info.validade.ano);
					gotoxy(35,35);printf("                                    ");
					gotoxy(35,36);printf("                                          ");
					fflush(stdin);
				}
			}
			fflush(stdin);
			info.excluido = 'n';
			salvar_dados();	
		}	
		cursor(1);
		gotoxy(48,28);printf("Deseja sair do cadastro (s/n)?:");		
		do{
			gotoxy(79,28);scanf("%c",&sair1);
			if(sair1!= 'S' && sair1!= 's'&& sair1!= 'N' && sair1!= 'n')
			{
				cursor(0);
				gotoxy(35,35);printf("<<Apenas S ou N>>");
				fflush(stdin);
				gotoxy(79,28);printf("           ");
				cursor(1);
				getch();
				gotoxy(35,35);printf("                  ");
			}
		}while(sair1!= 'S' && sair1!= 's' && sair1!= 'N' && sair1!= 'n');
		if(sair1=='s' || sair1=='S')
			return;
	}while(sair1=='n' || sair1=='N');
	return;
}
void titulo()
{
		int y=5;
		int x=43;
		textcolor(BLACK);
		gotoxy(38,3);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
		gotoxy(38,4);printf("%c%c      ",219,219);
		gotoxy(38,5);printf("%c%c%c%c%c%c  ",219,219,219,219,219,219);
		gotoxy(38,6);printf("%c%c      ",219,219);
		gotoxy(38,7);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
		gotoxy(56,10);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219);
		gotoxy(56,11);printf("%c%c     %c%c",219,219,219,219);
		gotoxy(56,12);printf("%c%c     %c%c",219,219,219,219); 
		gotoxy(56,13);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219); 
		gotoxy(56,14);printf("%c%c     %c%c",219,219,219,219);  
		textcolor(12);
		for(int i=y-2;i<=y+9;i++)
		{
			for(int j=x+6;j<=x+10;j++)
			{
				gotoxy(j,i);printf("%c",219);
			}
		}
		for(int j=x-6;j<=x+22;j++)
		{
			gotoxy(j,y+3);printf("%c",219);
			gotoxy(j,y+4);printf("%c",219);
		}
		textcolor(BLACK);
		gotoxy(8,16);printf(" ___                            _      ");
		gotoxy(8,17);printf("| __> ___  _ _  _ _ _  ___  __ <_> ___ ");
		gotoxy(8,18);printf("| _> <_> || '_>| ' ' |<_> |/   | |<_> |");
		gotoxy(8,19);printf("|_|  <___||_|  |_|_|_|<___|\\__ |_|<___|");
		gotoxy(50,16);printf(" ___   ___     ___                         ");
		gotoxy(50,17);printf("| __> | . |   |    \ _ _  ___ ___  ___  ___");
		gotoxy(50,18);printf("| _>  |   |   | | || '_>/ . \/ . |<_> |<_-<");
		gotoxy(50,19);printf("|___> |_|_|   |___/|_|  \___/ \_. |<___|/__/");
		gotoxy(50,20);printf("                            <___'         ");
}
void cruz()
{
		int y=7;
		int x=43;
		int A;
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(A=1; A<=100; A++)
		{
			gotoxy(A,2);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(A=1; A<=40; A++)
		{
			gotoxy(100,A);printf("%c",219); //direito
		}
		gotoxy(100,40);printf("%c",219); //canto inferior direito
		for(A=100; A>=1; A--)
		{
			gotoxy(A,40);printf("%c",219); //baixo
		}
		gotoxy(1,40);printf("%c",219); //canto inferior esquerdo
		for(A=40; A>=1; A--)
		{
			gotoxy(1,A);printf("%c",219); //esquerda 
		}
		titulo();
		textcolor(8);
		for(A=23; A<=82; A++)
		{
			gotoxy(A,22);printf("%c",219); 
		}
		for(A=23; A<=38; A++)
		{
			gotoxy(23,A);printf("%c",219); 
		}
		for(A=23; A<=38; A++)
		{
			gotoxy(82,A);printf("%c",219); 
		}	
		for(A=23; A<=82; A++)
		{
			gotoxy(A,38);printf("%c",219); 
		}
}
void saida()
{
textcolor(YELLOW);
gotoxy(32,19);printf("	           %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,20);printf("         %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,21);printf("      %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,22);printf("    %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,23);printf("   %c%c%c%c%c      %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//28--34
gotoxy(33,24);printf("  %c%c%c%c%c   %c%c%c%c%c%c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//27---29,43--46
gotoxy(33,25);printf(" %c%c%c%c   %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//26---28, 29,31
gotoxy(33,26);printf("%c%c%c%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c   %c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//32--33, 51--53
gotoxy(33,27);printf("%c%c%c%c%c%c%c%c%c%c     %c%c%c%c%c%c%c%c     %c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//31-36, 43-47
gotoxy(33,28);printf("%c%c%c%c%c%c%c%c%c%c     %c%c%c%c%c%c          %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//31-36,41-51
gotoxy(33,29);printf("%c%c%c%c%c%c%c%c%c%c     %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//31-36
gotoxy(33,30);printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,31);printf("%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,32);printf(" %c%c%c%c%c%c%c%c%c%c%c%c%c %c%c%c%c%c%c%c%c%c %c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//35,45
gotoxy(33,33);printf("  %c%c%c%c%c%c%c%c%c%c%c%c%c         %c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//36,44
gotoxy(33,34);printf("   %c%c%c%c%c%c%c%c%c%c%c%c%c%c     %c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);//38---43
gotoxy(33,35);printf("    %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,36);printf("      %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(33,37);printf("         %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
gotoxy(32,38);printf("	           %c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);        
}
void final()
{
		int y=5;
		int x=43;
		textcolor(BLACK);
		gotoxy(38,3);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
		gotoxy(38,4);printf("%c%c      ",219,219);
		gotoxy(38,5);printf("%c%c%c%c%c%c  ",219,219,219,219,219,219);
		gotoxy(38,6);printf("%c%c      ",219,219);
		gotoxy(38,7);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
		gotoxy(56,10);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219);
		gotoxy(56,11);printf("%c%c     %c%c",219,219,219,219);
		gotoxy(56,12);printf("%c%c     %c%c",219,219,219,219); 
		gotoxy(56,13);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219); 
		gotoxy(56,14);printf("%c%c     %c%c",219,219,219,219);  
		textcolor(12);
		for(int i=y-2;i<=y+9;i++)
		{
			for(int j=x+6;j<=x+10;j++)
			{
				gotoxy(j,i);printf("%c",219);
			}
		}
		for(int j=x-6;j<=x+22;j++)
		{
			gotoxy(j,y+3);printf("%c",219);
			gotoxy(j,y+4);printf("%c",219);
		}
		saida();
}
void mostra_dados()
{
	textcolor(BLACK);
	gotoxy(30,10);printf("%d",info.codigo);
	gotoxy(28,12);printf("%s",info.nome);
	gotoxy(30,14);printf("%s",info.funcao);
	gotoxy(28,16);printf("%d",info.tipo);	
	gotoxy(29,18);printf("%.2f",info.preco);
	gotoxy(34,20);printf("%s",info.fabricante);
	gotoxy(32,22);printf("%c",info.generico);
	gotoxy(31,24);printf("%c",info.reserva);
	gotoxy(40,26);printf("%d",info.validade.dia);
	gotoxy(43,26);printf("%d",info.validade.mes);
	gotoxy(46,26);printf("%d",info.validade.ano);
}
void tela_dados3(const char parte[30])
{
	textcolor(12);
	gotoxy(22,10);printf("CODIGO:");
	gotoxy(22,12);printf("NOME:");
	gotoxy(22,14);printf("FUNCAO:");
	gotoxy(22,16);printf("TIPO:");
	gotoxy(22,18);printf("PRECO:");
	gotoxy(22,20);printf("FABRICANTE:");
	gotoxy(22,22);printf("GENERICO:");
	gotoxy(22,24);printf("RESERVA:");
	gotoxy(22,26);printf("DATA DE VALIDADE:");	
}
void excluir_dados()
{
	abrir_arquivo("rb+");
	int aux_codigo,F;
	long fposicao;
	char conf;
	char sair1;
	do
	{
		F = 0;
		rewind(fp);
		system("cls");
		desenhos ();
		tela_dados3("EXCLUSŽO");
		textcolor(BLACK);
	    gotoxy(15,5); printf("Digite o c¢digo a ser excluido (digite zero para encerrar): ");
	    scanf("%d", &aux_codigo );
	    if(aux_codigo == 0)
		{
			system("cls");
			return;
		}
	    do
	    {
			fread( &info,sizeof(info),1,fp);
			if ( info.codigo == aux_codigo && info.excluido == 'n' ) //SOMENTE SE NÃO FOI EXCLUIDO
			{
		   		F = 1;
		   		fposicao = ftell(fp); // guarda a posição do registro atual do arquivo
		   		mostra_dados(); // um registro nunca pode ser excluído sem antes ser apresentado ao usuário
			   	gotoxy(18,30);printf("Confirma exclus%co ? (S/N): ",198);
			   	// exclusão é uma operação crítica, por isso, sempre será confirmada pelo usuário
				fflush(stdin);
				do 
			   	{
			    	gotoxy(46,30); conf = getche();
			   	}while( conf != 's' && conf != 'S' && conf != 'n' && conf != 'N');
			   	if( conf == 's' || conf == 'S' )
			   	{
			   		info.excluido='s';
					fseek (fp,fposicao-(sizeof(info)),SEEK_SET); 
					fflush(fp);
					if(fwrite (&info,sizeof(info),1,fp)==1)
					{
						fflush (fp);
						gotoxy(18,32);printf("Cadastro exclu%cdo com sucesso!",161);
						getch();
					}	
			   	}
			}
		} while ((!F) && (!feof(fp)));  
		if (F==0 && aux_codigo!=0)
		{
			gotoxy(18,30);printf("****** C¢digo nao encontrado ******");
			getch();
			continue;
		}
		gotoxy(16,32);printf("Deseja sair da exclus%co (s/n)?:",198);
		do
		{
			fflush(stdin);
			gotoxy(48,32);sair1 = getche();
		}while( sair1 != 's' && sair1 != 'S' && sair1 != 'n' && sair1 != 'N' );
		if(sair1=='s' || sair1=='S')
		{
			system("cls");
			return;
		}
	}while(true);
}
void reativacao()
{
	abrir_arquivo("rb+");
	int aux_codigo,F;
	long fposicao;
	char conf;
	char sair1;
	do
	{
		F = 0;
		rewind(fp);
		system("cls");
		desenhos ();
		tela_dados3("REATIVAÇÃO");
		textcolor(BLACK);
	    gotoxy(15,5); printf("Digite o c¢digo a ser reativado (digite zero para encerrar): ");
	    scanf("%d", &aux_codigo );
	    if(aux_codigo == 0)
		{
			system("cls");
			return;
		}
	    do
	    {
			fread( &info,sizeof(info),1,fp);
			if ( info.codigo == aux_codigo && info.excluido == 's' ) //SOMENTE SE NÃO FOI EXCLUIDO
			{
		   		F = 1;
		   		fposicao = ftell(fp); // guarda a posição do registro atual do arquivo
		   		mostra_dados(); // um registro nunca pode ser excluído sem antes ser apresentado ao usuário
			   	gotoxy(18,30);printf("Confirma reativa%c%co ? (S/N): ",135,198);
			   	// exclusão é uma operação crítica, por isso, sempre será confirmada pelo usuário
				fflush(stdin);
				do 
			   	{
			    	gotoxy(46,30); conf = getche();
			   	}while( conf != 's' && conf != 'S' && conf != 'n' && conf != 'N');
			   	if( conf == 's' || conf == 'S' )
			   	{
			   		info.excluido='n';
					fseek (fp,fposicao-(sizeof(info)),SEEK_SET); 
					fflush(fp);
					if(fwrite (&info,sizeof(info),1,fp)==1)
					{
						fflush (fp);
						gotoxy(18,32);printf("Cadastro reativado com sucesso!");
						getch();
					}	
			   	}
			}
		} while ((!F) && (!feof(fp)));  
		if (F==0 && aux_codigo!=0)
		{
			gotoxy(18,30);printf("****** C¢digo nao encontrado ******");
			getch();
			continue;
		}
		gotoxy(16,32);printf("Deseja sair da reativa%c%co (s/n)?:",135,198);
		do
		{
			fflush(stdin);
			gotoxy(48,32);sair1 = getche();
		}while( sair1 != 's' && sair1 != 'S' && sair1 != 'n' && sair1 != 'N' );
		if(sair1=='s' || sair1=='S')
		{
			system("cls");
			return;
		}
	}while(true);
}
void desenhos ()
{
	int A;
	int y=7;
	int x=43;
	int c;
	textcolor(2);
	gotoxy(1,1);printf("%c",219); //canto superior esquerdo
	for(c=2; c<=99; c++)
	{
		gotoxy(c,1);printf("%c",219); //cima
	}
	gotoxy(100,1);printf("%c",219); //canto superior direito
	for(c=2; c<=39; c++)
	{
		gotoxy(100,c);printf("%c",219); //direito
	}
	gotoxy(100,39);printf("%c",219); //canto inferior direito
	for(c=99; c>=2; c--)
	{
		gotoxy(c,39);printf("%c",219); //baixo
	}
	gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
	for(c=38; c>=2; c--)
	{
		gotoxy(1,c);printf("%c",219); //esquerda 
	}
	bordinha();
}
int letras(int aux)
{
	textcolor(2);
	if(aux==4)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,31);printf("%c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,32);printf("%c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
	if(aux==10)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,31);printf("%c%c     %c%c %c%c      ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,32);printf("%c%c     %c%c %c%c      ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c  ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,34);printf("%c%c     %c%c %c%c      ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c      ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
	if(aux==16)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
	if(aux==21)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c    %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c    %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c    %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c    %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c     %c%c   %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c      %c%c %c%c  ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c       %c%c%c   ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
	if(aux==27)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c    %c%c     %c%c %c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c    %c%c     %c%c  %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c    %c%c     %c%c  %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c    %c%c     %c%c  %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c     %c%c   %c%c   %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c      %c%c %c%c    %c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c       %c%c%c    %c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
	}
	if(aux==32)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c    %c%c     %c%c %c%c%c%c %c%c    %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c    %c%c     %c%c  %c%c  %c%c%c   %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c    %c%c     %c%c  %c%c  %c%c%c%c  %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c    %c%c     %c%c  %c%c  %c%c %c%c %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c     %c%c   %c%c   %c%c  %c%c  %c%c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c      %c%c %c%c    %c%c  %c%c   %c%c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c       %c%c%c    %c%c%c%c %c%c    %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
	if(aux==38)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c    %c%c     %c%c %c%c%c%c %c%c    %c%c %c%c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c    %c%c     %c%c  %c%c  %c%c%c   %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c    %c%c     %c%c  %c%c  %c%c%c%c  %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c    %c%c     %c%c  %c%c  %c%c %c%c %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c     %c%c   %c%c   %c%c  %c%c  %c%c%c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c      %c%c %c%c    %c%c  %c%c   %c%c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c       %c%c%c    %c%c%c%c %c%c    %c%c %c%c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
	}
	if(aux==42)
	{
		gotoxy(13,30);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c    %c%c     %c%c %c%c%c%c %c%c    %c%c %c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,31);printf("%c%c     %c%c %c%c       %c%c%c   %c%c%c    %c%c     %c%c  %c%c  %c%c%c   %c%c %c%c     %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,32);printf("%c%c     %c%c %c%c       %c%c%c%c %c%c%c%c    %c%c     %c%c  %c%c  %c%c%c%c  %c%c %c%c     %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,33);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c   %c%c %c%c%c %c%c    %c%c     %c%c  %c%c  %c%c %c%c %c%c %c%c     %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,34);printf("%c%c     %c%c %c%c       %c%c     %c%c     %c%c   %c%c   %c%c  %c%c  %c%c%c%c %c%c     %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,35);printf("%c%c     %c%c %c%c       %c%c     %c%c      %c%c %c%c    %c%c  %c%c   %c%c%c %c%c     %c%c %c%c     %c%c",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219); 
		gotoxy(13,36);printf("%c%c%c%c%c%c%c%c  %c%c%c%c%c%c%c%c %c%c     %c%c       %c%c%c    %c%c%c%c %c%c    %c%c %c%c%c%c%c%c%c%c   %c%c%c%c%c%c%c ",219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219,219);
	}
}
void exit()
{
	int y=7;
		int x=43;
		int A;
		textcolor(2);
		gotoxy(1,1);printf("%c",219); //canto superior esquerdo
		for(A=2; A<=99; A++)
		{
			gotoxy(A,1);printf("%c",219); //cima
		}
		gotoxy(100,1);printf("%c",219); //canto superior direito
		for(A=2; A<=39; A++)
		{
			gotoxy(100,A);printf("%c",219); //direito
		}
		gotoxy(100,39);printf("%c",219); //canto inferior direito
		for(A=99; A>=2; A--)
		{
			gotoxy(A,39);printf("%c",219); //baixo
		}
		gotoxy(1,39);printf("%c",219); //canto inferior esquerdo
		for(A=38; A>=2; A--)
		{
			gotoxy(1,A);printf("%c",219); //esquerda 
		}
		titulo();
}
void informacoes()
{
	exit();
	int r;
	gotoxy(30,22);printf("Bem vindos ao nosso projeto de inform%ctica!",160);
	gotoxy(9,24);printf("Este programa foi desenvolvido pelos alunos:");
	textcolor(12);
	gotoxy(54,24);printf("Agnes Bressan (01) e Eduardo Coutinho (13)");
	textcolor(BLACK);
	gotoxy(9,26);printf("da turma");
	textcolor(BLUE);
	gotoxy(18,26);printf("81A do CTI - Col%cgio T%ccnico Industrial Prof.Isaac Portal Rold%cn",130,130,160);
	textcolor(BLACK);
	gotoxy(82,26);printf(".Com o aux%clio",161);
	textcolor(BLACK);
	gotoxy(9,28);printf("da professora");
	textcolor(BLUE);
	gotoxy(23,28);printf("Ariane Scarelli");
	textcolor(BLACK);
	gotoxy(38,28);printf(", desenvolvemos um programa respons%cvel por simular o sis-",160);
	gotoxy(9,30);printf("tema de gerenciamento de uma farm%ccia!",160);
	gotoxy(9,32);printf("Apenas o Dev C++ foi utilizado para a constru%c%co do projeto.",135,198);
	textcolor(LIGHTBLUE);
	gotoxy(23,35);printf("Digite esc para sair");
	r=getche();
	if(r==27)
	{
		return;
	}
}
void inicio()
{
	int y=5;
	int x=43;
	int aux=0;
	textcolor(BLACK);
	gotoxy(38,3);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
	gotoxy(38,4);printf("%c%c      ",219,219);
	gotoxy(38,5);printf("%c%c%c%c%c%c  ",219,219,219,219,219,219);
	gotoxy(38,6);printf("%c%c      ",219,219);
	gotoxy(38,7);printf("%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219);
	gotoxy(56,10);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219);
	gotoxy(56,11);printf("%c%c     %c%c",219,219,219,219);
	gotoxy(56,12);printf("%c%c     %c%c",219,219,219,219); 
	gotoxy(56,13);printf("%c%c%c%c%c%c%c%c%c",219,219,219,219,219,219,219,219,219,219); 
	gotoxy(56,14);printf("%c%c     %c%c",219,219,219,219); 
	textcolor(12); 
	for(int i=y-2;i<=y+9;i++)
	{
		for(int j=x+6;j<=x+10;j++)
		{
			gotoxy(j,i);printf("%c",219);
		}
	}
	for(int j=x-6;j<=x+22;j++)
	{
		gotoxy(j,y+3);printf("%c",219);
		gotoxy(j,y+4);printf("%c",219);
	}
	float por=0;
	textcolor(BLACK);
	gotoxy(30,18);printf("_____________________________________________");
	gotoxy(30,21);printf("_____________________________________________");
	for(int k=30;k<75;k++)
	{
		textcolor(LIGHTBLUE);
		Sleep(110); //********************
		gotoxy(k,20);
		char teste;
		teste=219;
		printf("%c",219);
		gotoxy(27,20);
		textcolor(BLACK);
		printf("%.0f%%",por);
		por+=2.31;
		aux++;
		letras(aux);
	}
	textcolor(12);
}
main()
{
	char c;
	int a=24;
	int sair;
	SetConsoleTitle("E&A Drogas");
	system("mode con:cols=100 lines=40"); //aumenta a tela para 120 colunas e 35 linhas	
	textcolor(12); // cor de letra
	textbackground(WHITE); // cor de fundo
	system("cls"); 
	cursor(0);
	inicio();
	system("cls");
	cruz();
	do
	{
		sair=1;
		textcolor(2);
		textcolor(BLACK);
		gotoxy(35,24);printf("Cadastro dos rem%cdios <Farmac%cutico>",130,136);
		gotoxy(35,26);printf("Pesquisa de rem%cdios",130);
		gotoxy(35,28);printf("Altera%c%co",135,198);
		gotoxy(35,30);printf("Exclus%co de rem%cdio",198,130);
		gotoxy(35,32);printf("Reativa%c%co de dados",135,198);
		gotoxy(35,34);printf("Info do Sistema");
		gotoxy(35,36);printf("Sair");
		gotoxy(33,a); printf("%c", 62);//62 é o caractere '>'
		c=getch();
		gotoxy(33,a); printf(" ");
		switch(c)//movimento das setas
		{
			case 72 : //seta para cima
				gotoxy(36,a);printf(" ");
				a-=2;
				if(a<24)
				{
					a=36;	
				}
				gotoxy(33,a); printf("%c", 62);
				break;
			case 80 : //seta para baixo
				gotoxy(33,a);printf(" ");
				a+=2;
				if(a>36)
				{
					a=24;
				}
				gotoxy(33,a); printf("%c", 62);
				break;
		}
		textbackground(WHITE);
		switch(c)//Quando teclar enter para escolher opção
		{
			case 13: //teclou enter
				if(a==24)
				{
					abrir_arquivo("ab+");
					cursor(1);
					digitar_dados();
					cursor(0);	
					system("cls");
					cruz();
				}
				else
				if(a==26)
				{
					abrir_arquivo("rb");
					cursor(1);
					pesquisa_geral();
					cursor(0);	
					system("cls");
					cruz();
				}
				else
				if(a==28)
				{
					abrir_arquivo("rb+"); //modo leitura e escrita, o arquivo deve existir
					alterar_dados();
					cursor(0);
					abrir_arquivo("rb"); //modo leitura, o arquivo deve existir
					//consultar_dados();
					cursor(0);
					system("cls");
					cruz();
					fclose(fp);
				}
				if(a==30)
				{
					system("cls");
					abrir_arquivo("rb+"); 
					desenhos();
					cursor(1);
					excluir_dados();
					cursor(0);
					system("cls");
					cruz();
				}
				else
				if(a==32)
				{
					reativacao();
					cruz();
				}
				else 
				if(a==34)
				{
					system("cls");
					cursor(0);
					informacoes();
					system("cls");
					cruz();
				}
				else
				if(a==36)
				{
									
					system("cls");
					final();
					textcolor(BLACK);
					gotoxy(33,17); printf("Obrigado por utilizar nosso sistema! :)");
					sair=0;
				}
		}
	}while(sair!=0);
	gotoxy(100,37);printf(" ");
	Sleep(2000);
}
