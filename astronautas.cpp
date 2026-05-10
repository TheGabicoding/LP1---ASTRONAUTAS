#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum Estado_voo {
PLANEJADO, 
EM_CURSO, 
FINALIZADO_C_SUCESSO, 
FINALIZADO_C_EXPLOSAO
};

class Astronauta {
public:

string CPF;
string nome;
int idade;
bool vivo;
bool disponivel;

Astronauta() {
vivo = true;
disponivel = true;
}
};

class Voo {
public:
int codigovoo;
vector<string> CPFastronautas;
Estado_voo estado;

Voo(){
estado = PLANEJADO;
CPFastronautas = {};
}
};

void cadastrar_astronauta(vector<Astronauta> &astronautas, string CPF, int idade, string nome) {
for (int i = 0; i < astronautas.size(); i++) {
if (astronautas[i].CPF == CPF){
cout << "Erro: astronauta ja existe" << endl;
return;
}
}
Astronauta naustro;
naustro.CPF = CPF;
naustro.idade = idade;
naustro.nome = nome;
astronautas.push_back(naustro);
}

void cadastrar_voo(vector<Voo> &voos, int codigovoo) {
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
cout << "Erro: voo ja existe" << endl;
return;
}
}
Voo novoo;
novoo.codigovoo = codigovoo;
voos.push_back(novoo);
}

void add_astrovoo(vector<Astronauta> &astronautas, vector<Voo> &voos,string CPF, int codigovoo){
bool v_encontrado = false;
bool a_encontrado = false;
int indicevoo = -1;
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
v_encontrado = true;
indicevoo = i;
if (voos[i].estado != PLANEJADO){
cout << "Erro: voo nao esta planejado" << endl;
return;
}
}
}
if (v_encontrado == false){
cout << "Erro: voo nao existe" << endl;
return;
}
for (int i = 0; i < astronautas.size(); i++){
if (astronautas[i].CPF == CPF){
a_encontrado = true;
if (astronautas[i].vivo == false){
cout << "Erro: astronauta morto" << endl;
return;
}
}
}
if (a_encontrado == false){
cout << "Erro: astronauta nao existe" << endl;
return;
}
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
if (voos[indicevoo].CPFastronautas[i] == CPF){
cout << "Erro: astronauta ja esta no voo" << endl;
return;
}
}
voos[indicevoo].CPFastronautas.push_back(CPF);
}

void remove_astro(vector<Astronauta> &astronautas, vector<Voo> &voos, string CPF, int codigovoo){
bool v_encontrado = false;
bool a_encontrado = false;
int indicevoo = -1;
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
v_encontrado = true;
indicevoo = i;
if (voos[i].estado != PLANEJADO){
cout << "Erro: voo nao esta planejado" << endl;
return;
}
}
}
if (v_encontrado == false){
cout << "Erro: voo nao existe" << endl;
return;
}
for (int i = 0; i < astronautas.size(); i++){
if (astronautas[i].CPF == CPF){
a_encontrado = true;
}
}
if (a_encontrado == false){
cout << "Erro: astronauta nao existe" << endl;
return;
}
bool no_voo = false;
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
if (voos[indicevoo].CPFastronautas[i] == CPF){
no_voo = true;
voos[indicevoo].CPFastronautas.erase(voos[indicevoo].CPFastronautas.begin() + i);
break;
}
}
if (no_voo == false){
cout << "Erro: astronauta nao esta no voo" << endl;
}
}

void lancar_voo(vector<Astronauta> &astronautas, vector<Voo> &voos, int codigovoo){
bool v_encontrado = false;
int indicevoo = -1;
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
v_encontrado = true;
indicevoo = i;
if (voos[i].estado != PLANEJADO){
cout << "Erro: voo nao esta planejado" << endl;
return;
}
}
}
if (v_encontrado == false){
cout << "Erro: voo nao existe" << endl;
return;
}
if (voos[indicevoo].CPFastronautas.size() == 0){
cout << "Erro: voo sem astronautas" << endl;
return;
}
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
string cpf_atual = voos[indicevoo].CPFastronautas[i];
for (int j = 0; j < astronautas.size(); j++){
if (astronautas[j].CPF == cpf_atual){
if (astronautas[j].vivo == false || astronautas[j].disponivel == false){
cout << "Erro: astronauta morto ou indisponivel" << endl;
return;
}
}
}
}
voos[indicevoo].estado = EM_CURSO;
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
string cpf_atual = voos[indicevoo].CPFastronautas[i];
for (int j = 0; j < astronautas.size(); j++){
if (astronautas[j].CPF == cpf_atual){
astronautas[j].disponivel = false;
}
}
}
}

void explodir_voo(vector<Astronauta> &astronautas, vector<Voo> &voos, int codigovoo){
bool v_encontrado = false;
int indicevoo = -1;
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
v_encontrado = true;
indicevoo = i;
if (voos[i].estado != EM_CURSO){
cout << "Erro: voo nao esta em curso" << endl;
return;
}
}
}
if (v_encontrado == false){
cout << "Erro: voo nao existe" << endl;
return;
}
voos[indicevoo].estado = FINALIZADO_C_EXPLOSAO;
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
string cpf_atual = voos[indicevoo].CPFastronautas[i];
for (int j = 0; j < astronautas.size(); j++){
if (astronautas[j].CPF == cpf_atual){
astronautas[j].vivo = false;
astronautas[j].disponivel = false;
}
}
}
}

void finalizar_voo(vector<Astronauta> &astronautas, vector<Voo> &voos, int codigovoo){
bool v_encontrado = false;
int indicevoo = -1;
for (int i = 0; i < voos.size(); i++){
if (voos[i].codigovoo == codigovoo){
v_encontrado = true;
indicevoo = i;
if (voos[i].estado != EM_CURSO){
cout << "Erro: voo nao esta em curso" << endl;
return;
}
}
}
if (v_encontrado == false){
cout << "Erro: voo nao existe" << endl;
return;
}
voos[indicevoo].estado = FINALIZADO_C_SUCESSO;
for (int i = 0; i < voos[indicevoo].CPFastronautas.size(); i++){
string cpf_atual = voos[indicevoo].CPFastronautas[i];
for (int j = 0; j < astronautas.size(); j++){
if (astronautas[j].CPF == cpf_atual){
astronautas[j].disponivel = true;
}
}
}
}

void listar_voos(vector<Astronauta> &astronautas, vector<Voo> &voos){
Estado_voo estados_ordem[4] = {PLANEJADO, EM_CURSO, FINALIZADO_C_SUCESSO, FINALIZADO_C_EXPLOSAO};
string nomes_estados[4] = {"Planejados", "Em curso", "Finalizados com sucesso", "Finalizados com explosao"};
for (int e = 0; e < 4; e++){
cout << nomes_estados[e] << ":" << endl;
for (int i = 0; i < voos.size(); i++){
if (voos[i].estado == estados_ordem[e]){
cout << "Voo: " << voos[i].codigovoo << endl;
cout << "Passageiros:" << endl;
for (int j = 0; j < voos[i].CPFastronautas.size(); j++){
string cpf = voos[i].CPFastronautas[j];
string nome_astro = "";
for (int k = 0; k < astronautas.size(); k++){
if (astronautas[k].CPF == cpf){
nome_astro = astronautas[k].nome;
}
}
cout << cpf << " - " << nome_astro << endl;
}
}
}
}
}

void listar_mortos(vector<Astronauta> &astronautas, vector<Voo> &voos){
cout << "Astronautas mortos:" << endl;
for (int i = 0; i < astronautas.size(); i++){
if (astronautas[i].vivo == false){
cout << astronautas[i].CPF << " - " << astronautas[i].nome << endl;
cout << "Voos: ";
for (int j = 0; j < voos.size(); j++){
if (voos[j].estado != PLANEJADO){
for (int k = 0; k < voos[j].CPFastronautas.size(); k++){
if (voos[j].CPFastronautas[k] == astronautas[i].CPF){
cout << voos[j].codigovoo << " ";
}
}
}
}
cout << endl;
}
}
}

int main(){
vector<Astronauta> astronautas;
vector<Voo> voos;
string comando;

while (cin >> comando) {
if (comando == "FIM") {
break;
}
if (comando == "CADASTRAR_ASTRONAUTA") {
string CPF, nome;
int idade;
cin >> CPF >> idade;
getline(cin >> ws, nome);
cadastrar_astronauta(astronautas, CPF, idade, nome);
}
if (comando == "CADASTRAR_VOO") {
int codigovoo;
cin >> codigovoo;
cadastrar_voo(voos, codigovoo);
}
if (comando == "ADICIONAR_ASTRONAUTA"){
string CPF;
int codigovoo;
cin >> CPF >> codigovoo;
add_astrovoo(astronautas, voos, CPF, codigovoo);
}
if (comando == "REMOVER_ASTRONAUTA"){
string CPF;
int codigovoo;
cin >> CPF >> codigovoo;
remove_astro(astronautas, voos, CPF, codigovoo);
}
if (comando == "LANCAR_VOO"){
int codigovoo;
cin >> codigovoo;
lancar_voo(astronautas, voos, codigovoo);
}
if (comando == "EXPLODIR_VOO"){
int codigovoo;
cin >> codigovoo;
explodir_voo(astronautas, voos, codigovoo);
}
if (comando == "FINALIZAR_VOO"){
int codigovoo;
cin >> codigovoo;
finalizar_voo(astronautas, voos, codigovoo);
}
if (comando == "LISTAR_VOOS"){
listar_voos(astronautas, voos);
}
if (comando == "LISTAR_MORTOS"){
listar_mortos(astronautas, voos);
}
}
}
