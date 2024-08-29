// Aluno: Vitor Augusto dos Santos
// Prontuario: SP3132048
// Aluno: Gustavo Bezerra de Andrade
// Prontuario: SP
// Turma: TADS Noturno 2º Semestre

/***********************************************************************************
 *                                     INCLUDES
***********************************************************************************/ 
#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <memory.h>
#include <time.h>
#include <malloc.h> 
#include <locale.h>

/***********************************************************************************
 *                                    ARQUIVOS
***********************************************************************************/ 
#define ARQCLI "CLIENTES.DAT"
#define ARQESTAG "ESTAGIARIOS.DAT"
#define ARQADV "ADVOGAGOS.DAT"
#define ARQDISPOADV "DISPONIBILIDADE_ADV.DAT"
#define ARQCASOATRIB "CASOSATRIBUIDOS.DAT"
#define ARQAGENDA "AGENDA.DAT"

/***********************************************************************************
 *                              VALORES PRÉ DEFINIDOS
***********************************************************************************/ 
#define TAMNOME 50
#define ESPECIALIDADE 50
#define Scliente_MIN 1412

/***********************************************************************************
 *                            CRIAÇÃO DAS STRUCTS
***********************************************************************************/ 
//Struct Clientes
typedef struct
{
    int cod;
    char dtAtendimento[10+1];
    char hrAtendimento[5+1];
    char hrChegada[5+1];
    char comoConheceu[50+1];
    char atendente[TAMNOME + 1];
    char pessoaFisJuri[1+1];
    char nomeCliente[TAMNOME+1];
    char genero[15+1];
    char pertLGBT[1+1];
    char etnia[8+1];
    char dtNascimento[5+1];
    char nacionalidade[15+1];
    char naturalidade[2+1];
    long cpf;
    char rg[9+1];
    char endereco[50+1];
    int celular;
    char usaWpp[1+1];
    int outroTel;
    char email[15+1];
    char escolaridade[20+1];
    char profissao[20+1];
    char situacaoEmprego[15+1];
    char estadoCivil[12+1];
    char temFilhos[1+1];
    int filhosMorando;
    int totalPessoasFam;
    char beneficioSocial[1+1];
    float valBeneficio;
    float rendaMes;
    float rendTotal;
    char gastoMedico[1+1];
    float valGastoMedico;
    char investimentoFinanc[1+1];
    float valInvestFinanceiro;
    char temCasa[1+1];
    float valCasa;
    char temApto[1+1];
    char temTerreno[1+1];
    float valTerreno;
    char temImovelComerc[1+1];
    float valImovelComerc;
    char temCarro[1+1];
    float valCarro;
    char violenciaDomestica[1+1];
    char resumoCaso[200+1];
    char ramoDireito[20+1];
    char temPerfilAssist[1+1];
} CLIENTES;

//Struct Advogados
typedef struct{
    int oab;
    char nomeAdv [35+1];
    char especialidade [25+1];
    char cpf [11+1];
    char emailAdv [40+1] ;
    char celularAdv [11+1];
    int anoIngresso;
} ADVOGADOS;

//Struct disponibilidade advogados 
typedef struct{
    int oab;
    int diaSemana;
    char horaIni [5+1];
    char horaFim [5+1];
    char formato;
} DISPOADV;

//Struct casos atribuidos
typedef struct{
    int cpf;
    int cdAtendimento;
    int codEstag;
    char diAtribuido [10+1];
    char hrAtribuido [5+1];
} CASOSATRIB;

//Struct Estagiarios
typedef struct{
    char codEstag [7+1];
    char nomeEstag [20+1] ;
    char celularEstag [11+1];
    char emailEstag [40+1];
    char tipo;
} ESTAGIARIOS;

//Struct agendamento
typedef struct{
    char codEstagiario[7+1];
    int oab;
    char dtAgendada[11+1];
    char hrAgendado[5+1];
    char dtInscrito[11+1];
    char hrInscrito[5+1];
    char areaDireito[25+1];
    char tpOrientacao[35+1];
    char temPrzFatal [3+1];
    char przFatal[11+1];
    char observacoes[25+1];
    char numProcesso[25+1];
    char foiAtend[25+1];
} AGENDAMENTO;

/***********************************************************************************
 *                               VARIAVEIS GLOBAIS
***********************************************************************************/ 
FILE *arq;
char conf, repetir;
int codigo = 1;
char linha[50];
int op = -1;

/***********************************************************************************
 *                               MENSAGEM DE ERRO
***********************************************************************************/ 
void erro (void){
    system("cls");
    printf("ERRO"); 
    getch();
}

/***********************************************************************************
 *                            PREPARAÇÃO DA FILA
***********************************************************************************/ 
typedef int TIPOCHAVE;
#define true 1
#define false 0
typedef int bool;

typedef struct{
    TIPOCHAVE chave;
    AGENDAMENTO agenda;
} REGISTRO;

typedef struct aux{
    REGISTRO reg;
    struct aux *PROX;
} ELEMENTO;

typedef ELEMENTO *PONT;

typedef struct{
    PONT inicio;
    PONT fim;
} fila;

/***********************************************************************************
 *                          CRIAÇÃO E IMPLEMENTAÇÃO DA FILA
***********************************************************************************/ 
// Iniciar fila
void inicializarFila(fila *f){
    f -> inicio = NULL;
    f -> fim = NULL;
}

// Retorna o tamanho da fila
int tamanho (fila *f){
    PONT end = f -> inicio;
    int tam = 0;
    while (end != NULL){
        tam++;
        end = end -> PROX;
    } 
    return tam;
}

// Exibir os elementos da estrutura
void exibirFila(fila *f, int oab){
    PONT end = f->inicio;
    system("cls");
    
    if(end == NULL) 
        printf("Nao houve nenhum agendamento!\n\n");
    
    else{
        printf("FILA DE ESTAGIARIOS\n\n");
        printf("%-11s | %-14s | %-14s | %-14s | %-14s | %-15s | %-28s | %-14s | %-15s | %-20s | %-26s | %-26s\n", "Estagiario", "Data agendada", "Hora agendada", "Data inscrito", "Hora inscrito", "Area de direito", "Tipo orientacao", "Prazo fatal", "Data prazo fatal", "Observacoes", "Nº processo", "Atendido");
        printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            while(end != NULL){
                if(end->reg.chave == oab)
                    printf("%-11s | %-14s | %-14s | %-14s | %-14s | %-15s | %-28s | %-14s | %-16s | %-20s | %-25s | %-26s\n", end->reg.agenda.codEstagiario, end->reg.agenda.dtAgendada, end->reg.agenda.hrAgendado, end->reg.agenda.dtInscrito, end->reg.agenda.hrInscrito, end->reg.agenda.areaDireito, end->reg.agenda.tpOrientacao, end->reg.agenda.temPrzFatal, end->reg.agenda.przFatal, end->reg.agenda.observacoes, end->reg.agenda.numProcesso, end->reg.agenda.foiAtend);
                printf("------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                end = end -> PROX;
            }
    }
    system("pause");
}

// Aidicionar elemento na fila - verifica se a fila esta vazia
bool estaVazia(fila *f){
    if(f -> inicio == NULL)
        return true;
    return false;
}

// Função para inserir um novo elemento de agendamente na fila
REGISTRO agendaFila(){
    
    FILE *arqFila = fopen(ARQAGENDA, "r");
    REGISTRO r;  
    AGENDAMENTO agd;

    while(!feof(arqFila)){
        fread(&agd, sizeof(agd), 1, arqFila);
        if(!feof(arqFila) && strcmp(agd.foiAtend, "Em espera") == 0){
            r.chave = agd.oab;
            sprintf(r.agenda.codEstagiario, "%s", agd.codEstagiario);
            r.agenda.oab = agd.oab;
            sprintf(r.agenda.dtAgendada, "%s", agd.dtAgendada);
            sprintf(r.agenda.hrAgendado, "%s", agd.hrAgendado);
            sprintf(r.agenda.dtInscrito, "%s", agd.dtInscrito);  
            sprintf(r.agenda.hrInscrito, "%s", agd.hrInscrito); 
            sprintf(r.agenda.areaDireito, "%s", agd.areaDireito);  
            sprintf(r.agenda.tpOrientacao, "%s", agd.tpOrientacao);
            sprintf(r.agenda.temPrzFatal, "%s", agd.temPrzFatal); 
            sprintf(r.agenda.przFatal, "%s", agd.przFatal); 
            sprintf(r.agenda.observacoes, "%s", agd.observacoes);  
            sprintf(r.agenda.numProcesso, "%s", agd.numProcesso);
            sprintf(r.agenda.foiAtend, "%s", agd.foiAtend);
        }
    }
    
    fclose(arqFila);
    return r;
}

// Preencher fila com arquivo AGENDA.DAT
void preencherFilaAgenda(fila *f){
    FILE *arqFila = fopen(ARQAGENDA, "r");
    REGISTRO r, *reg;  
    AGENDAMENTO agd;
    int cont=0;
    PONT novo = (PONT) malloc(sizeof(ELEMENTO));

    while(!feof(arqFila)){
        fread(&agd, sizeof(agd), 1, arqFila);
        if(!feof(arqFila) && strcmp(agd.foiAtend, "Em espera") == 0){
            r.chave = agd.oab;
            sprintf(r.agenda.codEstagiario, "%s", agd.codEstagiario);
            r.agenda.oab = agd.oab;
            sprintf(r.agenda.dtAgendada, "%s", agd.dtAgendada);
            sprintf(r.agenda.hrAgendado, "%s", agd.hrAgendado);
            sprintf(r.agenda.dtInscrito, "%s", agd.dtInscrito);  
            sprintf(r.agenda.hrInscrito, "%s", agd.hrInscrito); 
            sprintf(r.agenda.areaDireito, "%s", agd.areaDireito);  
            sprintf(r.agenda.tpOrientacao, "%s", agd.tpOrientacao);
            sprintf(r.agenda.temPrzFatal, "%s", agd.temPrzFatal); 
            sprintf(r.agenda.przFatal, "%s", agd.przFatal); 
            sprintf(r.agenda.observacoes, "%s", agd.observacoes);  
            sprintf(r.agenda.numProcesso, "%s", agd.numProcesso);
            sprintf(r.agenda.foiAtend, "%s", agd.foiAtend);
            novo -> reg = r;
            novo -> PROX = NULL;
            if(f -> inicio == NULL)
                f -> inicio = novo;
            else
                f -> fim -> PROX = novo;
            f -> fim = novo;
            cont++;
        }
    } 
    system("cls");
    printf("Foram adicionados %i registros na fila\n\n", cont);
    system("pause");
    fclose(arqFila);

}

// Cadastrar elemento na fila
bool inserirNaFila(fila *f){
    REGISTRO elem;
    PONT novo = (PONT) malloc(sizeof(ELEMENTO));
    elem = agendaFila();
    novo -> reg = elem;
    novo -> PROX = NULL;
    if(f -> inicio == NULL)
        f -> inicio = novo;
    else
        f -> fim -> PROX = novo;
    f -> fim = novo;
    system("cls");
    printf("\nEnfileirado com sucesso!\n\n");
    system("pause");
    return true;
}

bool excluirDaFila(fila *f, REGISTRO *reg){
    if(f->inicio == NULL)
        return false;
    *reg = f->inicio->reg;
    PONT apagar = f->inicio;
    f->inicio = f->inicio->PROX;
    free(apagar);
    if(f->inicio == NULL)
        f->fim = NULL;
    return true;
}

/***********************************************************************************
 *                            MENU PRINCIPAL DO SISTEMA
***********************************************************************************/ 
void menuPrincipal(){
    setlocale (LC_ALL, "Portuguese"); 
    while (op != 0)
    {
        system("cls");
        printf("------------ DEPARTAMENTO JUDICIARIO -------------\n");
        printf("           1 -  Triagem                           \n");
        printf("           2 -  Exibir clientes                   \n");
        printf("           3 -  Acompanhamento de casos           \n");
        printf("           4 -  Adicionar publicacao              \n");
        printf("           5 -  Adicionar advogado (ok)               \n"); // <-- Gustavo
        printf("           6 -  Exibir advogado (ok)                  \n"); // <-- Gustavo
        printf("           7 -  Adicionar disponibilidade (ok)        \n"); // <-- Gustavo
        printf("           8 -  Atender estagiario (teste)               \n"); 
        printf("           9 -  Adicionar estagiario (ok)             \n"); // <-- Gustavo
        printf("          10 -  Exibir estagiario (ok)                \n"); // <-- Gustavo
        printf("          11 -  Agendar atendimento com advogado (ok) \n"); // <-- Gustavo
        printf("          12 -  Atribuir estagiario               \n");
        printf("          13 -  Exibir agendamentos (ok)              \n"); // <-- Gustavo
        printf("           0 -  Sair (ok)                             \n");
        printf("--------------------------------------------------\n");
        printf("        Selecione a opcao desejada: ");
        fflush(stdin);
        scanf("%d", &op);

        switch (op) {
            case  1: triagem(); break; // Triagem de clientes <- INCOMPLETO
            case  2: printf("Exibir clientes"); break;
            case  3: printf("Acompanhamento de casos"); break;
            case  4: printf("Adicionar publicações"); break;
            case  5: cadastrarAdvogado(); break; // Adicionar advogados
            case  6: consultarAdvogados(); break; // Exibir advogados
            case  7: adicionarDisponibilidade(); break; // Registrar disponibilidade - advogado
            case  8: atenderEstag(); break; // Atender fila de estagiarios <- EM TESTE
            case  9: cadastrarEstagiario(); break; // Adicionar estagiario
            case 10: consultarEstagiario(); break; // Exibir estagiarios
            case 11: agendarAtend(); break; // Agenda atendimento com advogado
            case 12: printf("Atribuir estagiario"); break;
            case 13: consultarAgendamentos(); break; // Atender estagiario 
            case  0: exit(0); break; // Fechar o programa
            default: erro(); break; // Opção escolhida inválida
        }   
    } 
}

/***********************************************************************************
 *                    VALIDAR ARQUIVO DE CLIENTES - TRIAGEM
***********************************************************************************/ 
void testaArquivoCliente(){
    arq = fopen(ARQCLI, "r");

    CLIENTES cl;

    if(arq != NULL){

    while(!feof(arq)) fread(&cl, sizeof(cl), 1, arq);
    int num = cl.cod;
        if(num != NULL){
            codigo = num + 1;
            fclose(arq);
        } 
    } 
}

/***********************************************************************************
 *                            CONTROLE DE ADVOGADOS
***********************************************************************************/ 
//Cadastrar Advogados <-- Gustavo 
void cadastrarAdvogado(){

    arq = fopen(ARQADV, "a"); // variavel que recebe o arquivo de advogados aberto

    int oab; // variavel de oab

    ADVOGADOS adv; // criando uma struct adv

    system("cls");
    printf("---------------- CADASTRO DE ADVOGADOS ----------------\n");

    //Recebendo os valores de entrada
    printf("OAB: ");
    scanf("%i", &oab);

    if(verificarOab(oab) == -1){ // verifica se a oab já está cadastrada, caso nao, cadastra o novo adv
        adv.oab = oab;

        fflush(stdin);
        printf("Nome: ");
        gets(adv.nomeAdv);

        fflush(stdin);
        printf("Especialidade: ");
        gets(adv.especialidade);

        fflush(stdin);
        printf("CPF: ");
        gets(adv.cpf);

        fflush(stdin);
        printf("E-mail: ");
        gets(adv.emailAdv);

        fflush(stdin);
        printf("Celular: ");
        gets(adv.celularAdv);

        printf("Ano de ingresso: ");
        scanf("%i", &adv.anoIngresso);

        //Registrando em um arquivo os dados de entrada
        fwrite(&adv, sizeof(adv), 1, arq);

        printf("\n\nAdvogado [%s] cadastrado com sucesso!\n\n", adv.nomeAdv);
    } else 
        printf("OAB [%i] ja cadastrada no sistema!\n\n", oab);

    system("pause");

    fclose(arq); // fecha o arquivo
}

//Consultar advogados <-- Gustavo
void consultarAdvogados(){

    arq = fopen(ARQADV, "r");

    ADVOGADOS adv;

    int buscaOab, controle, opc=-1;

    controle = 0;

    system("cls");

    if (arq == NULL){
        printf("O Arquivo [ADVOGADOS.DAT] nao existe!\n\n");
        system("pause");
    }

    else {

        printf("------------ EXIBIR ADVOGADOS -------------\n");
        printf("          1 - Pesquisar OAB                \n");
        printf("          2 - Pesquisa geral               \n");
        printf("-------------------------------------------\n");
        printf("    Selecione uma opcao: ");
        scanf("%i", &opc);

        if(opc == 1){
            system("cls");
            printf("Digite a OAB para pesquisa: ");
            scanf("%i", &buscaOab);
            buscarOab(buscaOab); // procura oab do adv
        }

        if(opc == 2){

            FILE *arqTmp = fopen("ADVOGADOS.TMP", "w");

            system("cls");
            fprintf(arqTmp, "%-6s | %-30s | %-25s | %-11s | %-40s | %-11s | %-4s\n", "OAB", "Nome", "Especialidade", "CPF", "E-mail", "Celular", "Ano de ingresso");
            fprintf(arqTmp, "--------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            while(!feof(arq)){
                fread(&adv, sizeof(adv), 1, arq);
                if(!feof(arq)){
                    fprintf(arqTmp, "%-6i | %-30s | %-25s | %-11s | %-40s | %-11s | %-4i\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.cpf, adv.emailAdv, adv.celularAdv, adv.anoIngresso);
                    fprintf(arqTmp, "--------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                }
            }
            fclose(arqTmp);
            system("start ADVOGADOS.TMP");
            system("pause");
            remove("ADVOGADOS.TMP");
        }
    }
}

// Buscar OAB <-- Gustavo
void buscarOab(int oab){

    arq = fopen(ARQADV, "r");

    ADVOGADOS adv;

    int controle = -1;

    while(!feof(arq) && controle == -1){ // enquanto o arquivo nao estiver vazio e o controle continuar em -1, mostre os dados
        fread(&adv, sizeof(adv), 1, arq);
        if(!feof(arq) && oab == adv.oab){
            printf("\n------------- ADVOGADO CADASTRADO --------------");
            printf("\nOAB: %i\nNome: %s\nEspecialidade: %s\nCPF: %s\nE-mail: %s\nCelular: %s\nAno de ingresso: %i", adv.oab, adv.nomeAdv, adv.especialidade, adv.cpf, adv.emailAdv, adv.celularAdv, adv.anoIngresso);
            printf("\n-------------------------------------------------\n\n");
            controle = 1;
            break;
        }
    }

    if(controle == -1) // caso o controle ainda seja -1, mas nao exista no arquivo, mostre que não foi encontrado 
        printf("\nOAB [%i] informada nao consta nos registros!\n\n", oab);
    
    fclose(arq);
    system("pause"); 
}

// Verifica se o advogado esta cadastrado / Usado na função adicionarDisponibilidade() <-- Gustavo
int verificarOab(int oab){

    FILE *arquivo = fopen(ARQADV, "r"); // abre o arquivo em modo de leitura

    ADVOGADOS adv; // struct adv

    int controle = -1; // variavel de controle -1

    while(!feof(arquivo) && controle == -1){ // verifica se o arquivo está vazio
        fread(&adv, sizeof(adv), 1, arquivo); // le o arquivo
        if(!feof(arquivo) && oab == adv.oab){ // verifica se a oab digitada está presente no arquivo
            controle = 1; // controle passa a ser um e o loop encerra
            break;
        }
    }

    fclose(arquivo); // fecha o arquivo
    return controle;
}

// Adicionar disponibilidade de advogados <-- Gustavo
void adicionarDisponibilidade(){

    DISPOADV dAdv;
    
    int oab;

    arq = fopen(ARQDISPOADV, "a");

    system("cls");

    if (arq == NULL){
        printf("O Arquivo [DISPONIBILIDADE_ADV.DAT] nao existe!\n\n");
        system("pause");
    } else {

        printf("---------------- CADASTRO DE DISPONIBILIDADE DO ADVOGADO ----------------\n");

        //Recebendo os valores de entrada
        printf("OAB: ");
        scanf("%i", &oab);

        if(verificarOab(oab) == 1){

            dAdv.oab = oab;

            fflush(stdin);
            printf("Dia da semana (2-segunda...6-sexta): ");
            scanf("%i", &dAdv.diaSemana);

            fflush(stdin);
            printf("Hora inicio (hh:mm): ");
            gets(dAdv.horaIni);

            fflush(stdin);
            printf("Hora fim (hh:mm): ");
            gets(dAdv.horaFim);

            fflush(stdin);
            printf("Formato (P-presencial/R-remoto): ");
            scanf("%c", &dAdv.formato);

            strupr(&dAdv.formato);

            //Registrando em um arquivo os dados de entrada
            fwrite(&dAdv, sizeof(dAdv), 1, arq);

            printf("\n\nDiponibilidade cadastrada com sucesso!\n\n");

            system("pause");

            fclose(arq);       

        } else {
            printf("\nOAB [%i] informada nao consta nos registros!\n\n", oab);
            system("pause");
        }
    }

}

// Plantão de advogados
void plantao(){

    ADVOGADOS adv;
    DISPOADV dAdv;

    FILE *arqAdv = fopen(ARQADV, "r");
    FILE *arqDadv = fopen(ARQDISPOADV, "r");
    FILE *arqTmp = fopen("PLANTAO.TMP", "w");

    if(arqAdv == NULL || arqDadv == NULL){
        printf("Nao foi possivel visualizar o plantao de advogados, arquivos faltando!\n\n");
        system("pause");
    } else {

        system("cls");
        fprintf(arqTmp, "%-6s | %-58s | %-40s | %-15s | %-13s | %-13s | %-13s\n", "OAB", "Nome e especialidade", "E-mail", "Dia da semana", "Hora inicio", "Hora fim", "Formato");
        fprintf(arqTmp, "-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        while(!feof(arqDadv)){
            fread(&dAdv, sizeof(dAdv), 1, arqDadv);
            if(!feof(arqDadv)){
            while(!feof(arqAdv)){
                fread(&adv, sizeof(adv), 1, arqAdv);
                if(dAdv.oab == adv.oab && !feof(arqAdv)){
                    if(dAdv.formato == 'R'){
                        if(dAdv.diaSemana == 2)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Segunda", dAdv.horaIni, dAdv.horaFim, "Remoto");
                        if(dAdv.diaSemana == 3)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Terca", dAdv.horaIni, dAdv.horaFim, "Remoto");
                        if(dAdv.diaSemana == 4)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Quarta", dAdv.horaIni, dAdv.horaFim, "Remoto");
                        if(dAdv.diaSemana == 5)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Quinta", dAdv.horaIni, dAdv.horaFim, "Remoto");
                        if(dAdv.diaSemana == 6)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Sexta", dAdv.horaIni, dAdv.horaFim, "Remoto");
                        fprintf(arqTmp, "-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                    }
                    if(dAdv.formato == 'P'){
                        if(dAdv.diaSemana == 2)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Segunda", dAdv.horaIni, dAdv.horaFim, "Presencial");
                        if(dAdv.diaSemana == 3)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Terca", dAdv.horaIni, dAdv.horaFim, "Presencial");
                        if(dAdv.diaSemana == 4)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Quarta", dAdv.horaIni, dAdv.horaFim, "Presencial");
                        if(dAdv.diaSemana == 5)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Quinta", dAdv.horaIni, dAdv.horaFim, "Presencial");
                        if(dAdv.diaSemana == 6)
                            fprintf(arqTmp, "%-6i | %-30s [%-25s] | %-40s | %-15s | %-13s | %-13s | %-13s\n", adv.oab, adv.nomeAdv, adv.especialidade, adv.emailAdv, "Sexta", dAdv.horaIni, dAdv.horaFim, "Presencial");
                        fprintf(arqTmp, "-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                    }
                    fseek(arqAdv, 0, SEEK_SET);
                    break;
                }
            }
          }
        }
        fclose(arqAdv);
        fclose(arqDadv);
        fclose(arqTmp);
        system("start PLANTAO.TMP");
    }    
}

// Consultar todos os agendamentos de estagiario
void consultarAgendamentos(){
    arq = fopen(ARQAGENDA, "r");

    AGENDAMENTO agd;

    system("cls");

    if (arq == NULL){
        printf("O Arquivo [AGENDA.DAT] nao existe!\n\n");
        system("pause");
    }
    
    else {
        FILE *arqTmp = fopen("AGENDA.TMP", "w");

        system("cls");
        fprintf(arqTmp, "%-11s | %-6s | %-14s | %-14s | %-14s | %-14s | %-15s | %-28s | %-14s | %-15s | %-20s | %-26s | %-26s\n", "Estagiario", "OAB", "Data agendada", "Hora agendada", "Data inscrito", "Hora inscrito", "Area de direito", "Tipo orientacao", "Prazo fatal", "Data prazo fatal", "Observacoes", "Nº processo", "Atendido");
        fprintf(arqTmp, "----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        while(!feof(arq)){
            fread(&agd, sizeof(agd), 1, arq);
            if(!feof(arq)){
                fprintf(arqTmp, "%-11s | %-6i | %-14s | %-14s | %-14s | %-14s | %-15s | %-28s | %-14s | %-16s | %-20s | %-25s | %-26s\n", agd.codEstagiario, agd.oab, agd.dtAgendada, agd.hrAgendado, agd.dtInscrito, agd.hrInscrito, agd.areaDireito, agd.tpOrientacao, agd.temPrzFatal, agd.przFatal, agd.observacoes, agd.numProcesso, agd.foiAtend);
                fprintf(arqTmp, "----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
            }
        }
        fclose(arqTmp);
        system("start AGENDA.TMP");
        system("pause");
        remove("AGENDA.TMP");
    }        
}

// Atender estagiario
void atenderEstag(){

    fila *f;

    inicializarFila(&f);
    //inserirNaFila(&f);
    preencherFilaAgenda(&f);
    exibirFila(&f, 274840);

}

/***********************************************************************************
 *                            CONTROLE DE ESTAGIARIOS
***********************************************************************************/ 
// Cadastrar um novo estagiario <-- Gustavo
void cadastrarEstagiario(){
    arq = fopen(ARQESTAG, "a");

    ESTAGIARIOS est;

    char cod[7];

    system("cls");
    printf("---------------- CADASTRO DE ESTAGIARIO ----------------\n");

    //Recebendo os valores de entrada
    fflush(stdin);
    printf("Codigo do estagiario: ");
    gets(cod);

    if(verificarCodEstag(cod) == -1){

        sprintf(est.codEstag, "%s", cod);

        fflush(stdin);
        printf("Nome: ");
        gets(est.nomeEstag);

        fflush(stdin);
        printf("Celular: ");
        gets(est.celularEstag);

        fflush(stdin);
        printf("E-mail: ");
        gets(est.emailEstag);
    
        fflush(stdin);
        printf("Tipo (A - atendente/P - plantonista/V - vareiro): ");
        scanf("%c", &est.tipo);
        strupr(&est.tipo);

        //Registrando em um arquivo os dados de entrada
        fwrite(&est, sizeof(est), 1, arq);

        printf("\n\nEstagiario [%s] cadastrado com sucesso!\n\n", est.nomeEstag);

    } else
        printf("O codigo [%s] ja esta cadastrado no sistema!\n\n", cod);

    system("pause");
    fclose(arq);
}

//Consultar estagiarios <-- Gustavo
void consultarEstagiario(){

    arq = fopen(ARQESTAG, "r");

    ESTAGIARIOS est;

    system("cls");

    if (arq == NULL){
        printf("O Arquivo [ESTAGIARIOS.DAT] nao existe!\n\n");
        system("pause");
    }
    
    else {
        FILE *arqTmp = fopen("ESTAGIARIOS.TMP", "w");

        system("cls");
        fprintf(arqTmp, "%-8s | %-21s | %-12s | %-40s | %s\n", "Codigo", "Nome", "Celular", "E-mail", "Tipo");
        fprintf(arqTmp, "----------------------------------------------------------------------------------------------------\n");
        while(!feof(arq)){
            fread(&est, sizeof(est), 1, arq);
            if(!feof(arq)){
                fprintf(arqTmp, "%-8s | %-21s | %-12s | %-40s | %c\n", est.codEstag, est.nomeEstag, est.celularEstag, est.emailEstag, est.tipo);
                fprintf(arqTmp, "----------------------------------------------------------------------------------------------------\n");
            }
        }
        fclose(arqTmp);
        system("start ESTAGIARIOS.TMP");
        system("pause");
        remove("ESTAGIARIOS.TMP");
    }    
}

// Verificar codigo do estagiario <-- Gustavo
int verificarCodEstag(char cod[7]){

    FILE *arqui = fopen(ARQESTAG, "r");

    ESTAGIARIOS est;

    int controle = -1;

    while(!feof(arqui) && controle == -1){
        fread(&est, sizeof(est), 1, arqui);
        if(!feof(arqui) && strcmp(cod, est.codEstag) == 0){
            controle = 1;
            break;
        }
    }

    fclose(arqui);
    return controle;
}

// Agendar atendimento com advogado <-- Gustavo
void agendarAtend(){

    plantao();

    char pzFatal;

    //Capturando data e hora atuais
    struct tm *dt_hr_atual;
    time_t segundos;
    time(&segundos);
    dt_hr_atual = localtime(&segundos);

    AGENDAMENTO agd;

    arq = fopen(ARQAGENDA ,"a");

    if(arq == NULL){
        printf("O Arquivo [AGENDA.DAT] nao existe!\n\n");
        system("pause");
    } else {

    //Recebendo os valores de entrada
    fflush(stdin);
    printf("Codigo do estagiario: ");
    gets(agd.codEstagiario);

    if(verificarCodEstag(agd.codEstagiario) == 1){

        fflush(stdin);
        printf("OAB do advogado: ");
        scanf("%i", &agd.oab);

        if(verificarOab(agd.oab) == 1){

            fflush(stdin);
            printf("Data agendada (dd/MM/AAAA): ");
            gets(agd.dtAgendada);

            fflush(stdin);
            printf("Hora agendada (hh:mm): ");
            gets(agd.hrAgendado);

            sprintf(agd.dtInscrito, "%.2i/%.2i/%.4i",dt_hr_atual->tm_mday, dt_hr_atual->tm_mon+1, dt_hr_atual->tm_year+1900);
            printf("Data da inscricao: %s\n", agd.dtInscrito);
            
            sprintf(agd.hrInscrito, "%.2i:%.2i",dt_hr_atual->tm_hour, dt_hr_atual->tm_min);
            printf("Hora da inscricao: %s\n", agd.hrInscrito);

            fflush(stdin);
            printf("Area do direito: ");
            gets(agd.areaDireito);

            fflush(stdin);
            printf("Tipo de orientacao: ");
            gets(agd.tpOrientacao);

            fflush(stdin);
            printf("Possui prazo fatal? [s-sim]: ");
            scanf("%c", &pzFatal);
            strupr(&pzFatal);

            if(pzFatal == 'S'){
                sprintf(agd.temPrzFatal, "Sim");
                fflush(stdin);
                printf("Prazo fatal (dd/MM/AAAA): ");
                gets(agd.przFatal);
            } else {
                memset(agd.przFatal, '\0', sizeof(agd.przFatal));
                sprintf(agd.temPrzFatal, "Nao");
            }

            fflush(stdin);
            printf("Observacoes: ");
            gets(agd.observacoes);

            fflush(stdin);
            printf("Numero do processo: ");
            gets(agd.numProcesso);

            sprintf(agd.foiAtend, "Em espera");

            //Registrando em um arquivo os dados de entrada
            fwrite(&agd, sizeof(agd), 1, arq);

            printf("\n\nAgendamento efetuado com sucesso!\n\n");

        } else printf("OAB nao cadastrada no sistema!\n\n");

    } else printf("Codigo de estagiario nao registrado!\n\n");

    system("pause");

    remove("PLANTAO.TMP");
    fclose(arq);        

    }
}

/***********************************************************************************
 *                    CONTROLE DE CASOS - CLIENTES/TRIAGEM
***********************************************************************************/ 
//Cadastrar um caso na triagem
void triagem(){
    
    testaArquivoCliente();

    CLIENTES cliente;

    system("cls");

    arq = fopen(ARQCLI, "a");

    printf("---------------- CADASTRO DE CLIENTE ----------------\n");
    printf("Codigo: %i\n", codigo);

    printf("Nome: ");
    fflush(stdin);
    gets(cliente.nomeCliente);
  
    cliente.cod = codigo;

    system("cls");
    printf("\nCodigo:[%i]    Nome:[%s]\n", cliente.cod, cliente.nomeCliente);
    printf("\nConfirmar gravacao de registro? ['s'=sim]: ");
    scanf("%c",&conf);

        if(conf == 's'){
            fwrite(&cliente, sizeof(cliente), 1, arq);
            system("cls");
            printf("Registro [%i] [%s]\nGravado com sucesso!\n\n", cliente.cod, cliente.nomeCliente);
            fclose(arq);
            printf("Cadastrar outro? ['s'=sim]: ");
            fflush(stdin);
            scanf("%c", &repetir);

                if(repetir == 's') triagem();

        } else fclose(arq);
}

//Menu inicial
int main()
{
    menuPrincipal();
    return 0;
}