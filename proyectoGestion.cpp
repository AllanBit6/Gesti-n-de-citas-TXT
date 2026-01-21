//Librerias

#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <fstream>
#include <string.h>
#include <sstream>

//////////////////////////    Acortador    //////////////////////////////////////

using namespace std;

//////////////////////////    Clase para las Citas    //////////////////////////////////////

class Cita{
	
	//Atributos
	private:
		
		string hora, fecha, paciente, doctor, estado;
		int id;
		
	//Metodos
	public:
		
		//Setters
		void setH(string h);
		void setF(string f);
		void setP(string p);
		void setD(string d);
		void setE(string e);
		
		//Getters
		string getH();
		string getF();
		string getP();
		string getD();
		string getE();
		
		//Metodo Constructor
		
		void agendar();
		void modificar();
		void cancelar();
		void informe();

		
};


void Cita::setH(string h){
	hora == h;
}

void Cita::setF(string f){
	fecha = f;
}

void Cita::setP(string p){
	paciente = p;
}

void Cita::setD(string d){
	doctor = d;
}

void Cita::setE(string e){
	estado = e;
}

string Cita::getH(){
	return hora;
}

string Cita::getF(){
	return fecha;
}

string Cita::getP(){
	return paciente;
}

string Cita::getD(){
	return doctor;
}

string Cita::getE(){
	return estado;
}


//////////////////////////    Funcion Agendar    //////////////////////////////////////

void Cita::agendar(){

    system("cls");
    
    cout << "\t\t\t\t\t\tAGENDAR CITAS" << endl << endl;;
    ofstream registro;
    
    char nomArch[30] = "datos";

	//Asignacion de una ID random
    srand(time(NULL));
    id = rand() % 1000;

	//Mensajes
    cout << "Ingrese la hora" << endl;
    cin >> hora;
    cout << "Ingrese la fecha" << endl;;
    cin >> fecha;
    cout << "Ingrese el nombre del paciente" << endl;
    cin >> paciente;
    cout << "Ingrese el Doctor" << endl;
    cin >> doctor;
	
	//Asignacion del estado como vigente
    estado = "Vigente";
    
    //Conversion del ID a string
	stringstream ss;
	ss << id;
	string idStr;
	ss>>idStr;
    
    char idChar[30];
    
    strcpy(idChar,  idStr.c_str());
    
    strcat(nomArch, idChar);
    strcat(nomArch,".txt");
    

    if(registro.fail()){

        registro.open(nomArch, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl;
     
    }else{

        registro.open(nomArch, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl;
        
    }
    
    cout << endl;
    cout << "CITA AGENDADA EXITOSAMENTE" << endl;
    system("pause");
    system("cls");

}

///////////////////////    Funcion para modificar   /////////////////////////////////////////

void Cita::modificar(){
	
	system("cls");
	
	cout << "\t\t\t\t\t\tMODIFICAR CITAS" << endl << endl;;
	//Variables
	string id, linea, datos[8];

	//Contador de posicion
	
	size_t pos;
	int contador = 0;
	char reg[30], reg2[30] = "datos";
		
	//Conversion del archivo txt a variables
	cout << "Ingrese el ID de registro para modificar" << endl;
	cin >> reg;

	strcat(reg2, reg);
	strcat(reg2,".txt");
	fstream archivo (reg2);
	
	if(archivo.fail()){
		
		cout << "El registro no existe o no esta disponible" << endl;
		
	}else{
	
	while(getline(archivo, linea)){
		while((pos = linea.find("|"))!= string::npos){
			datos[contador] = linea.substr(0, pos);
			
			linea.erase(0, pos+1);
			
			contador++;		
			
		}	
		
		datos[contador] = linea;
		
	}

	id = datos[0];
	hora = datos[1];
	fecha = datos[2];
	paciente = datos[3];
	doctor = datos[4];
	estado = datos[5];
	
	cout << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl;
	
	if(estado != "Vigente"){
		
		cout << "-------------------------------------" << endl;
		cout << "La cita actualmente esta " << estado << endl;
			
	}else{
	
	cout << "Ingrese la nueva hora" << endl;
	cin >> hora;

	cout << "Ingrese el nombre del nuevo doctor" << endl;
	cin >> doctor;
	
	//Regresar los datos
	
	ofstream registro;
	
	if(registro.fail()){

        registro.open(reg2, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl;
     
    }else{
    	
    	registro.open(reg2, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl;
        
	}
	
	cout << "CITA MODIFICADA EXITOSAMENTE" << endl;
	
	}
	
	}
	system("pause");
	
}

///////////////////////    Funcion para Cancelar   /////////////////////////////////////////

void Cita::cancelar(){
	
	system("cls");
	
	cout << "\t\t\t\t\t\tCANCELAR CITAS" << endl << endl;;
	//Variables
	string id, hora, fecha, paciente, doctor, motStr, estado, linea, datos[8];

	//Contador de posicion
	size_t pos;

	int contador = 0, motivo;

	char reg[30], reg2[30] = "datos";
		
	//Conversion del archivo txt a variables
	cout << "ingrese el ID de registro para cancelar" << endl;
	cin >> reg;
	
	strcat(reg2, reg);
	strcat(reg2,".txt");
	fstream archivo (reg2);
	
	if(archivo.fail()){
		
		cout << "El registro no existe o no esta disponible..." << endl;
		
	}else{
	
	while(getline(archivo, linea)){
		while((pos = linea.find("|"))!= string::npos){
			datos[contador] = linea.substr(0, pos);
			
			linea.erase(0, pos+1);
			
			contador++;		
			
		}	
		
		datos[contador] = linea;
		
	}

	id = datos[0];
	hora = datos[1];
	fecha = datos[2];
	paciente = datos[3];
	doctor = datos[4];
	estado = datos[5];
	
	if(estado != "Vigente"){
		
		cout << "-------------------------------------" << endl;
		cout << "La cita actualmente esta " << estado << endl;
			
	}else{
	
	cout << "CITA ENCONTRADA!" << endl;
	system("pause");
	
	do{
	
	system("cls");
	cout << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << endl << endl;		
	
	cout << "Seleccion el motivo para cancelar su cita" << endl << endl;
	
	cout << "1. Cancelacion de agenda" << endl;
	cout << "2. Cita adelantada" << endl;
	cout << "3. Falta de insumos" << endl << endl;
	
	cin >> motivo;
	
	} while (motivo <= 0 || motivo > 3);
	
	cout << "CITA CANCELADA EXITOSAMENTE" << endl;
	estado = "Cancelado";
	
	//Seleccion para cancelacion de cita
	if (motivo == 1) motStr = " por Cancelacion de agenda";
	if (motivo == 2) motStr = " por Cita adelantada";
	if (motivo == 3) motStr = " por Falta de insumos";
	
	//Regresar los datos
	
	ofstream registro;
	
	if(registro.fail()){

        registro.open(reg2, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << motStr << endl;
     
    }else{
    	
    	registro.open(reg2, ios::out);
        registro << id << "|" << hora << "|" << fecha << "|" << paciente << "|" << doctor << "|" << estado << motStr << endl;
        
	}
	
	}
	}
	
	system("pause");
	
}

/////////////////////////     Aux     ///////////////////////////////////////

string aux(int i){
	
	int id = i;
	ifstream registro;
	string text;
	
	//Conversion del ID a string
	
	stringstream ss;
	string idStr;
	char idChar[30];
			
	char nomArchivo[30] = "datos";
		
	ss << id;
	ss>>idStr;
		
	strcpy(idChar, idStr.c_str());
	strcat(nomArchivo, idChar);
	strcat(nomArchivo, ".txt");
	
	registro.open(nomArchivo);
		
	if(registro.fail()){
			
		//cout << id << " Sin agenda";
		
	}else{
		
		getline(registro, text);		
		registro.close();
		
		cout << text << endl << endl;
		
	}	
		
	return text;	
	}
		
/////////////////////////     Funcion Informe     ///////////////////////////////////////

void Cita::informe(){
	
	system("cls");	
	int id = 1;
	
	cout << "\t\t\t\t\t\tINFORME DE CITAS" << endl << endl;
	
	cout << "HORA - FECHA - PACIENTE - DOCTOR - ESTADO" << endl << endl;
	
	for(int i = 0; i < 1000; i++){
		
		aux(id);
		id++;		
		
	}
	
    cout << endl;
    system("pause");
}

/////////////////////////     Funcion Principal     ///////////////////////////////////////

int main(int argv, char**argc){
	
	Cita citas;
	//system("color 1F");
	int opc = 0;

    while(true){
        system("cls");
        
        cout << endl << endl << endl << endl;
        cout << "\t\t\t\t\t\t1. Agendar Cita" << endl;
        cout << "\t\t\t\t\t\t2. Modificar Cita" << endl;
        cout << "\t\t\t\t\t\t3. Cancelar Cita" << endl;
        cout << "\t\t\t\t\t\t4. Ver Informe" << endl;
        cout << "\t\t\t\t\t\t5. Salir" << endl << endl;


		try{
			
			cout << "\t\t\t\t\t\tIngrese una opcion" << endl;
			cout << "\t\t\t\t\t\t";
        	cin >> opc;
        	
        	if(opc > 6 || opc <= 0) throw 1;
			else{
			
			switch(opc){
		
				case 1:{
			
					citas.agendar();
			
					break;
				}
		
				case 2:{
			
					citas.modificar();
			
					break;
				}
		
				case 3:{
			
					citas.cancelar();
			
					break;
				}
		
				case 4:{
				
					citas.informe();
			
					break;
				}
		
				case 5:{
				
					system("cls");
					cout << endl << endl << endl << endl << endl << endl << endl << endl << endl << endl;
					cout << "\t\t\t\t\t\t GRACIAS POR SU PREFERENCIA!" << endl;
					getch();
					exit(1);
			
					break;
				}
			
			}
			
			}
	
		}
	
		catch(...){
			
			cout<<endl;
			cout << "\t\t\t\t\tHa ingresado una opcion invalida!" << endl;
			cout <<"\t\t\t\t\t";
			system("pause");
			
		}
}
	
	return 0;

}
