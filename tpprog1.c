#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

//Nome: João Guerra Lopes
//Matrícula: 26.2.4013

typedef struct{ //estrutura com as informações para salvar o jogo
  char nome[51];
  char dificuldade;
  int movimentos;
  int** matriz;
} Jogador;

typedef struct { //estrutura com as informações para salvar no ranking
  char nome[51];
  int nivel;
  int movimentos;
} Ranking;

void imprimeLinha();
void instruções();
int jogoDificuldade1(Jogador *jogo);
int jogoDificuldade2(Jogador *jogo);
int jogoDificuldade3(Jogador *jogo);
int ** criaMatriz(int n, int m);
void liberaMatriz(int **matriz, int n);
void carregarJogoSalvo(Jogador *jogo, int *estadoJogo);
void visualizarRanking();
void salvar(Jogador *jogo);
void salvarRanking(Ranking binario);
void limpar_buffer();

int main(){
  Jogador jogo;
  jogo.matriz = NULL;
  char menu;
  int sair, estadoJogo = 1, n = 4, m, c1, c2, c3, c4, c5, c6, c7; //se estadoJogo for igual a 1 não há uma partida acontecendo, mas se for igual a 0 há uma partida que não terminou
  srand(time(NULL));
  do{
    imprimeLinha();
    printf("\n          POTION SORT - EM C\n"); //menu do jogo
    imprimeLinha();
    printf("\nN - Novo jogo");
    printf("\nC - Carregar jogo salvo");
    printf("\nR - Visualizar ranking");
    printf("\nS - Salvar");
    printf("\nA - Instruções");
    printf("\nX - Sair");
    printf("\nEscolha uma opção: ");
    scanf(" %c", &menu); //scanf para o jogador escolher as opções do menu
    limpar_buffer();
    switch(menu){
      case 'N':
      case 'n':
        printf("Digite o nome: ");
        fgets(jogo.nome, 51, stdin);
        for(int i = 0; jogo.nome[i] != '\0'; i++){ //retira o \n do nome
          if(jogo.nome[i] == '\n'){
            jogo.nome[i] = '\0';
          }
        }
        if(jogo.matriz != NULL){
          liberaMatriz(jogo.matriz, n); //se a matriz tiver alocada libera ela antes de alocar de novo
          jogo.matriz = NULL;
        }
        do{
          printf("Digite a dificuldade (F para fácil, M para médio e D para díficil): ");
          scanf(" %c", &jogo.dificuldade);
          switch(jogo.dificuldade){
            case 'F':
            case 'f':
              jogo.dificuldade = 'F';
              jogo.movimentos = 0;
              n = 4, m = 5, c1 = 4, c2 = 4, c3 = 4; //numero de linhas, numero de colunas e contadores
              jogo.matriz = criaMatriz(n, m);
              for(int i = 0; i < n; i++){
                for(int j = 0; j < m - 2; j++){
                  jogo.matriz[i][j] = (rand() % 3) + 1; //atribui um valor aleatorio entre 1 e 3 para a matriz
                  if(jogo.matriz[i][j] == 1){
                    c1--;
                  }
                  else if(jogo.matriz[i][j] == 2){
                    c2--;
                  }
                  else if(jogo.matriz[i][j] == 3){
                    c3--;
                  }
                  while(c1 < 0 || c2 < 0 || c3 < 0){ //contador para garantir que cada cor só apareça 4 vezes.
                    if(jogo.matriz[i][j] == 1){
                      c1++;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2++;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3++;
                    }
                    jogo.matriz[i][j] = (rand() % 3) + 1;
                    if(jogo.matriz[i][j] == 1){
                      c1--;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2--;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3--;
                    }
                  }
                }
              }
              for(int i = 0; i < n; i++){
                for(int j = m - 2; j < m; j++){ //atribui 0 para as últimas duas colunas da matriz
                  jogo.matriz[i][j] = 0;
                }
              }
              estadoJogo = jogoDificuldade1(&jogo);
              break;
            case 'M':
            case 'm':
              jogo.dificuldade = 'M';
              jogo.movimentos = 0;
              n = 4, m = 7, c1 = 4, c2 = 4, c3 = 4, c4 = 4, c5 = 4; //numero de linhas, numero de colunas e contadores
              jogo.matriz = criaMatriz(n, m);
              for(int i = 0; i < n; i++){
                for(int j = 0; j < m - 2; j++){
                  jogo.matriz[i][j] = (rand() % 5) + 1; //atribui um valor aleatorio entre 1 e 5 para a matriz
                  if(jogo.matriz[i][j] == 1){
                    c1--;
                  }
                  else if(jogo.matriz[i][j] == 2){
                    c2--;
                  }
                  else if(jogo.matriz[i][j] == 3){
                    c3--;
                  }
                  else if(jogo.matriz[i][j] == 4){
                    c4--;
                  }
                  else if(jogo.matriz[i][j] == 5){
                    c5--;
                  }
                  while(c1 < 0 || c2 < 0 || c3 < 0 || c4 < 0 || c5 < 0){ //contador para garantir que cada cor só apareça 4 vezes.
                    if(jogo.matriz[i][j] == 1){
                      c1++;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2++;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3++;
                    }
                    else if(jogo.matriz[i][j] == 4){
                      c4++;
                    }
                    else if(jogo.matriz[i][j] == 5){
                      c5++;
                    }
                    jogo.matriz[i][j] = (rand() % 5) + 1;
                    if(jogo.matriz[i][j] == 1){
                      c1--;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2--;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3--;
                    }
                    else if(jogo.matriz[i][j] == 4){
                      c4--;
                    }
                    else if(jogo.matriz[i][j] == 5){
                      c5--;
                    }
                  }
                }
              }
              for(int i = 0; i < n; i++){
                for(int j = m - 2; j < m; j++){ //atribui 0 para as últimas duas colunas da matriz
                  jogo.matriz[i][j] = 0;
                }
              }
              estadoJogo = jogoDificuldade2(&jogo);
              break;
            case 'D':
            case 'd':
              jogo.dificuldade = 'D';
              jogo.movimentos = 0;
              n = 4, m = 9, c1 = 4, c2 = 4, c3 = 4, c4 = 4, c5 = 4, c6 = 4, c7 = 4; //numero de linhas, numero de colunas e contadores
              jogo.matriz = criaMatriz(n, m);
              for(int i = 0; i < n; i++){
                for(int j = 0; j < m - 2; j++){
                  jogo.matriz[i][j] = (rand() % 7) + 1; //atribui um valor aleatorio entre 1 e 7 para a matriz
                  if(jogo.matriz[i][j] == 1){
                    c1--;
                  }
                  else if(jogo.matriz[i][j] == 2){
                    c2--;
                  }
                  else if(jogo.matriz[i][j] == 3){
                    c3--;
                  }
                  else if(jogo.matriz[i][j] == 4){
                    c4--;
                  }
                  else if(jogo.matriz[i][j] == 5){
                    c5--;
                  }
                  else if(jogo.matriz[i][j] == 6){
                    c6--;
                  }
                  else if(jogo.matriz[i][j] == 7){
                    c7--;
                  }
                  while(c1 < 0 || c2 < 0 || c3 < 0 || c4 < 0 || c5 < 0 || c6 < 0 || c7 < 0){ //contador para garantir que cada cor só apareça 4 vezes.
                    if(jogo.matriz[i][j] == 1){
                      c1++;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2++;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3++;
                    }
                    else if(jogo.matriz[i][j] == 4){
                      c4++;
                    }
                    else if(jogo.matriz[i][j] == 5){
                      c5++;
                    }
                    else if(jogo.matriz[i][j] == 6){
                      c6++;
                    }
                    else if(jogo.matriz[i][j] == 7){
                      c7++;
                    }
                    jogo.matriz[i][j] = (rand() % 7) + 1;
                    if(jogo.matriz[i][j] == 1){
                      c1--;
                    }
                    else if(jogo.matriz[i][j] == 2){
                      c2--;
                    }
                    else if(jogo.matriz[i][j] == 3){
                      c3--;
                    }
                    else if(jogo.matriz[i][j] == 4){
                      c4--;
                    }
                    else if(jogo.matriz[i][j] == 5){
                      c5--;
                    }
                    else if(jogo.matriz[i][j] == 6){
                      c6--;
                    }
                    else if(jogo.matriz[i][j] == 7){
                      c7--;
                    }
                  }
                }
              }
              for(int i = 0; i < n; i++){
                for(int j = m - 2; j < m; j++){ //atribui 0 para as últimas duas colunas da matriz
                  jogo.matriz[i][j] = 0;
                }
              }
              estadoJogo = jogoDificuldade3(&jogo);
              break;
            default:
              printf("Dificuldade inválida\n");
              break;
          }
        }while(jogo.dificuldade != 'F' && jogo.dificuldade != 'M' && jogo.dificuldade != 'D'); //pede a dificuldade de novo enquanto ela for diferente de F, M e D
        break;
      case 'C':
      case 'c':
        carregarJogoSalvo(&jogo, &estadoJogo);
        break;
      case 'R':
      case 'r':
        visualizarRanking();
        break;
      case 'S':
      case 's':
        if(estadoJogo == 1){ //só salva o jogo se tiver uma partida ativa, ou seja, com estadoJogo diferente de 1
          printf("\nNão existe uma partida para salvar!\n");
        }
        else{
          salvar(&jogo);
        }
        break;
      case 'A':
      case 'a':
        instruções();
        break;
      case 'X':
      case 'x':
        if(estadoJogo == 0){ //só pergunta se deseja salvar o jogo caso exista uma partida ativa, ou seja, com estadoJogo igual a 0
          printf("Deseja salvar o jogo atual? (Digite 1 para sim e 2 para não) ");
          scanf("%d", &sair);
          if(sair == 1){
            limpar_buffer(); //limpa buffer para o fgets não pegar o \n
            salvar(&jogo);
          }
        }
        break;
      default:
        printf("Opção invalida\n");
        break;
    }
  }while(menu != 'X' && menu != 'x'); //repete o menu de novo enquanto o jogador não digitar X ou x
  if(jogo.matriz != NULL){
    liberaMatriz(jogo.matriz, n); //se a matriz for diferente de NULL a libera
    jogo.matriz = NULL;
  }
  return 0;
}

void imprimeLinha(){
  for(int i = 0; i < 37; i++){
    printf("=");
  }
}

void instruções(){
  printf("Instruções do jogo\n");
  printf("Objetivo:\nOrganizar os liquidos entre os frascos até que cada garrafa tenha apenas um tipo de líquido. Algumas garrafas podem ficar vazias.\n");
  printf("Ao começar o jogo digite o nome e a dificuldade escolhida. Depois escolha um frasco de origem e um frasco de destino para mover o liquido do topo do frasco de origem até o frasco de destino.\nRepita esse último passo até obter a vitória.\n");
}

int jogoDificuldade1(Jogador *jogo){
  int origem, destino, porigem, pdestino;
  char voltar;
  Ranking binario;
  while(jogo->matriz[0][0] != jogo->matriz[1][0] || jogo->matriz[0][0] != jogo->matriz[2][0] || jogo->matriz[0][0] != jogo->matriz[3][0] || jogo->matriz[0][1] != jogo->matriz[1][1] || jogo->matriz[0][1] != jogo->matriz[2][1] || jogo->matriz[0][1] != jogo->matriz[3][1] || jogo->matriz[0][2] != jogo->matriz[1][2] || jogo->matriz[0][2] != jogo->matriz[2][2] || jogo->matriz[0][2] != jogo->matriz[3][2] || jogo->matriz[0][3] != jogo->matriz[1][3] || jogo->matriz[0][3] != jogo->matriz[2][3] || jogo->matriz[0][3] != jogo->matriz[3][3] || jogo->matriz[0][4] != jogo->matriz[1][4] || jogo->matriz[0][4] != jogo->matriz[2][4] || jogo->matriz[0][4] != jogo->matriz[3][4]){ //enquanto cada coluna tiver numeros diferentes nas suas linhas repete o jogo
    printf("          POTION SORT - NIVEL FACIL\n");
    printf("          F1   F2   F3   F4   F5\n");
    printf("         +--+ +--+ +--+ +--+ +--+\n");
    printf("Topo --> | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4]); //
    printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4]);
    printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4]);
    printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4]);
    printf("         +--+ +--+ +--+ +--+ +--+\n");
    printf("Movimentos realizados: %d\n\n", jogo->movimentos);
    printf("Digite a movimentação dos frascos (Digite 0 para voltar ao menu)\n\n");
    printf("Digite os frascos de origem e o destino: ");
    scanf("%d", &origem);
    if(origem == 0){
      printf("Deseja voltar ao menu principal (S/N): ");
      scanf(" %c", &voltar);
      if(voltar == 'S' || voltar == 's'){ //só volta ao menu se o jogador digitar 0 e depois S ou s
        return 0;
      }
      else{
        continue; //volta ao inicio da repetição se quiser continuar no jogo
      }
    }
    scanf("%d", &destino);
    limpar_buffer();
    if(origem < 1 || origem > 5 || destino < 1 || destino > 5 || origem == destino){ //se os frascos digitados não forem entre 1 e 5 o movimento é inválido e se a origem for igual ao destino também
      printf("Movimento inválido!\n");
      continue;
    }
    origem--;
    destino--; //decrementa origem e destino para os valores dos frascos serem equivalentes as posições da matriz
    if(jogo->matriz[2][origem] == 0){
      porigem = 3;
    }
    else if(jogo->matriz[1][origem] == 0){ //verifica qual posição da origem equivale a que vai ser deslocada para o outro frasco
      porigem = 2;
    }
    else if(jogo->matriz[0][origem] == 0){
      porigem = 1;
    }
    else{
      porigem = 0;
    }
    if(jogo->matriz[3][destino] == 0){
      pdestino = 3;
    }
    else if(jogo->matriz[2][destino] == 0){ //verifica qual posição do destino a tinta da origem vai ficar
      pdestino = 2;
    }
    else if(jogo->matriz[1][destino] == 0){
      pdestino = 1;
    }
    else{
      pdestino = 0;
    }
    if(jogo->matriz[0][destino] != 0 || jogo->matriz[3][origem] == 0){ //se a posição do destino for diferente de 0 ou a da origem igual a 0 o movimento é inválido
      printf("Movimento invalido!\n");
    }
    else if(pdestino != 3 && jogo->matriz[porigem][origem] != jogo->matriz[pdestino + 1][destino]){ //se a posição da tinta do destino não for no fundo da garrafa e a tinta da origem for diferente da tinta logo abaixo da posição de destino o movimento é invalido
      printf("Movimento invalido!\n");
    }
    else{
      jogo->matriz[pdestino][destino] = jogo->matriz[porigem][origem];
      jogo->matriz[porigem][origem] = 0;
      jogo->movimentos++;
    }
  }
  printf("          POTION SORT - NIVEL FACIL\n"); //imprime de novo os frascos depois da vitoria
  printf("          F1   F2   F3   F4   F5\n");
  printf("         +--+ +--+ +--+ +--+ +--+\n");
  printf("Topo --> | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4]);
  printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4]);
  printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4]);
  printf("         | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4]);
  printf("         +--+ +--+ +--+ +--+ +--+\n");
  printf("Parabéns! Você ajudou o Alquimista! Você fez %d movimentos\n", jogo->movimentos);
  strcpy(binario.nome, jogo->nome); //copia os valores tipo Jogador para o tipo Ranking
  binario.nivel = 1;
  binario.movimentos = jogo->movimentos;
  salvarRanking(binario);
  return 1;
}

int jogoDificuldade2(Jogador *jogo){
  int origem, destino, porigem, pdestino;
  char voltar;
  Ranking binario;
  while(jogo->matriz[0][0] != jogo->matriz[1][0] || jogo->matriz[0][0] != jogo->matriz[2][0] || jogo->matriz[0][0] != jogo->matriz[3][0] || jogo->matriz[0][1] != jogo->matriz[1][1] || jogo->matriz[0][1] != jogo->matriz[2][1] || jogo->matriz[0][1] != jogo->matriz[3][1] || jogo->matriz[0][2] != jogo->matriz[1][2] || jogo->matriz[0][2] != jogo->matriz[2][2] || jogo->matriz[0][2] != jogo->matriz[3][2] || jogo->matriz[0][3] != jogo->matriz[1][3] || jogo->matriz[0][3] != jogo->matriz[2][3] || jogo->matriz[0][3] != jogo->matriz[3][3] || jogo->matriz[0][4] != jogo->matriz[1][4] || jogo->matriz[0][4] != jogo->matriz[2][4] || jogo->matriz[0][4] != jogo->matriz[3][4] || jogo->matriz[0][5] != jogo->matriz[1][5] || jogo->matriz[0][5] != jogo->matriz[2][5] || jogo->matriz[0][5] != jogo->matriz[3][5] || jogo->matriz[0][6] != jogo->matriz[1][6] || jogo->matriz[0][6] != jogo->matriz[2][6] || jogo->matriz[0][6] != jogo->matriz[3][6]){ //enquanto cada coluna tiver numeros diferentes nas suas linhas repete o jogo
    printf("          POTION SORT - NIVEL MEDIO\n");
    printf("          F1   F2   F3   F4   F5   F6   F7\n");
    printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
    printf("Topo --> | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4], jogo->matriz[0][5], jogo->matriz[0][6]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4], jogo->matriz[1][5], jogo->matriz[1][6]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4], jogo->matriz[2][5], jogo->matriz[2][6]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4], jogo->matriz[3][5], jogo->matriz[3][6]);
    printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
    printf("Movimentos realizados: %d\n\n", jogo->movimentos);
    printf("Digite a movimentação dos frascos (Digite 0 para voltar ao menu)\n\n");
    printf("Digite os frascos de origem e o destino: ");
    scanf("%d", &origem);
    if(origem == 0){
      printf("Deseja voltar ao menu principal (S/N): ");
      scanf(" %c", &voltar);
      if(voltar == 'S' || voltar == 's'){ //só volta ao menu se o jogador digitar 0 e depois S ou s
        return 0;
      }
      else{
        continue; //volta ao inicio da repetição se quiser continuar no jogo
      }
    } 
    scanf("%d", &destino);
    limpar_buffer();
    if(origem < 1 || origem > 7 || destino < 1 || destino > 7 || origem == destino){ //se os frascos digitados não forem entre 1 e 7 o movimento é inválido e se a origem for igual ao destino também
      printf("Movimento inválido!\n");
      continue;
    }
    origem--;
    destino--; //decrementa origem e destino para os valores dos frascos serem equivalentes as posições da matriz
    if(jogo->matriz[2][origem] == 0){
      porigem = 3;
    }
    else if(jogo->matriz[1][origem] == 0){ //verifica qual posição da origem equivale a que vai ser deslocada para o outro frasco
      porigem = 2;
    }
    else if(jogo->matriz[0][origem] == 0){
      porigem = 1;
    }
    else{
      porigem = 0;
    }
    if(jogo->matriz[3][destino] == 0){
      pdestino = 3;
    }
    else if(jogo->matriz[2][destino] == 0){ //verifica qual posição do destino a tinta da origem vai ficar
      pdestino = 2;
    }
    else if(jogo->matriz[1][destino] == 0){
      pdestino = 1;
    }
    else{
      pdestino = 0;
    }
    if(jogo->matriz[0][destino] != 0 || jogo->matriz[3][origem] == 0){ //se a posição do destino for diferente de 0 ou a da origem igual a 0 o movimento é inválido
      printf("Movimento invalido!\n");
    }
    else if(pdestino != 3 && jogo->matriz[porigem][origem] != jogo->matriz[pdestino + 1][destino]){ //se a posição da tinta do destino não for no fundo da garrafa e a tinta da origem for diferente da tinta logo abaixo da posição de destino o movimento é invalido
      printf("Movimento invalido!\n");
    }
    else{
      jogo->matriz[pdestino][destino] = jogo->matriz[porigem][origem];
      jogo->matriz[porigem][origem] = 0;
      jogo->movimentos++;
    }
  }
  printf("          POTION SORT - NIVEL MEDIO\n"); //imprime de novo os frascos depois da vitoria
  printf("          F1   F2   F3   F4   F5   F6   F7\n");
  printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
  printf("Topo --> | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4], jogo->matriz[0][5], jogo->matriz[0][6]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4], jogo->matriz[1][5], jogo->matriz[1][6]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4], jogo->matriz[2][5], jogo->matriz[2][6]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4], jogo->matriz[3][5], jogo->matriz[3][6]);
  printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
  printf("Parabéns! Você ajudou o Alquimista! Você venceu com %d movimentos\n", jogo->movimentos);
  strcpy(binario.nome, jogo->nome); //copia os valores tipo Jogador para o tipo Ranking
  binario.nivel = 2;
  binario.movimentos = jogo->movimentos;
  salvarRanking(binario);
  return 1;
}

int jogoDificuldade3(Jogador *jogo){
  int origem, destino, porigem, pdestino;
  char voltar;
  Ranking binario;
  while(jogo->matriz[0][0] != jogo->matriz[1][0] || jogo->matriz[0][0] != jogo->matriz[2][0] || jogo->matriz[0][0] != jogo->matriz[3][0] || jogo->matriz[0][1] != jogo->matriz[1][1] || jogo->matriz[0][1] != jogo->matriz[2][1] || jogo->matriz[0][1] != jogo->matriz[3][1] || jogo->matriz[0][2] != jogo->matriz[1][2] || jogo->matriz[0][2] != jogo->matriz[2][2] || jogo->matriz[0][2] != jogo->matriz[3][2] || jogo->matriz[0][3] != jogo->matriz[1][3] || jogo->matriz[0][3] != jogo->matriz[2][3] || jogo->matriz[0][3] != jogo->matriz[3][3] || jogo->matriz[0][4] != jogo->matriz[1][4] || jogo->matriz[0][4] != jogo->matriz[2][4] || jogo->matriz[0][4] != jogo->matriz[3][4] || jogo->matriz[0][5] != jogo->matriz[1][5] || jogo->matriz[0][5] != jogo->matriz[2][5] || jogo->matriz[0][5] != jogo->matriz[3][5] || jogo->matriz[0][6] != jogo->matriz[1][6] || jogo->matriz[0][6] != jogo->matriz[2][6] || jogo->matriz[0][6] != jogo->matriz[3][6] || jogo->matriz[0][7] != jogo->matriz[1][7] || jogo->matriz[0][7] != jogo->matriz[2][7] || jogo->matriz[0][7] != jogo->matriz[3][7] || jogo->matriz[0][8] != jogo->matriz[1][8] || jogo->matriz[0][8] != jogo->matriz[2][8] || jogo->matriz[0][8] != jogo->matriz[3][8]){ //enquanto cada coluna tiver numeros diferentes nas suas linhas repete o jogo
    printf("          POTION SORT - NIVEL DIFICIL\n");
    printf("          F1   F2   F3   F4   F5   F6   F7   F8   F9\n");
    printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
    printf("Topo --> | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4], jogo->matriz[0][5], jogo->matriz[0][6], jogo->matriz[0][7], jogo->matriz[0][8]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4], jogo->matriz[1][5], jogo->matriz[1][6], jogo->matriz[1][7], jogo->matriz[1][8]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4], jogo->matriz[2][5], jogo->matriz[2][6], jogo->matriz[2][7], jogo->matriz[2][8]);
    printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4], jogo->matriz[3][5], jogo->matriz[3][6], jogo->matriz[3][7], jogo->matriz[3][8]);
    printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
    printf("Movimentos realizados: %d\n\n", jogo->movimentos);
    printf("Digite a movimentação dos frascos (Digite 0 para voltar ao menu)\n\n");
    printf("Digite os frascos de origem e o destino: ");
    scanf("%d", &origem);
    if(origem == 0){
      printf("Deseja voltar ao menu principal (S/N): ");
      scanf(" %c", &voltar);
      if(voltar == 'S' || voltar == 's'){ //só volta ao menu se o jogador digitar 0 e depois S ou s
        return 0;
      }
      else{
        continue; //volta ao inicio da repetição se quiser continuar no jogo
      }
    }
    scanf("%d", &destino);
    limpar_buffer();
    if(origem < 1 || origem > 9 || destino < 1 || destino > 9 || origem == destino){ //se os frascos digitados não forem entre 1 e 9 o movimento é inválido e se a origem for igual ao destino também
      printf("Movimento inválido!\n");
      continue;
    }
    origem--;
    destino--; //decrementa origem e destino para os valores dos frascos serem equivalentes as posições da matriz
    if(jogo->matriz[2][origem] == 0){
      porigem = 3;
    }
    else if(jogo->matriz[1][origem] == 0){ //verifica qual posição da origem equivale a que vai ser deslocada para o outro frasco
      porigem = 2;
    }
    else if(jogo->matriz[0][origem] == 0){
      porigem = 1;
    }
    else{
      porigem = 0;
    }
    if(jogo->matriz[3][destino] == 0){
      pdestino = 3;
    }
    else if(jogo->matriz[2][destino] == 0){ //verifica qual posição do destino a tinta da origem vai ficar
      pdestino = 2;
    }
    else if(jogo->matriz[1][destino] == 0){
      pdestino = 1;
    }
    else{
      pdestino = 0;
    }
    if(jogo->matriz[0][destino] != 0 || jogo->matriz[3][origem] == 0){ //se a posição do destino for diferente de 0 ou a da origem igual a 0 o movimento é inválido
      printf("Movimento invalido!\n");
    }
    else if(pdestino != 3 && jogo->matriz[porigem][origem] != jogo->matriz[pdestino + 1][destino]){ //se a posição da tinta do destino não for no fundo da garrafa e a tinta da origem for diferente da tinta logo abaixo da posição de destino o movimento é invalido
      printf("Movimento invalido!\n");
    }
    else{
      jogo->matriz[pdestino][destino] = jogo->matriz[porigem][origem];
      jogo->matriz[porigem][origem] = 0;
      jogo->movimentos++;
    }
  }
  printf("          POTION SORT - NIVEL DIFICIL\n"); //imprime de novo os frascos depois da vitoria
  printf("          F1   F2   F3   F4   F5   F6   F7   F8   F9\n");
  printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
  printf("Topo --> | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[0][0], jogo->matriz[0][1], jogo->matriz[0][2], jogo->matriz[0][3], jogo->matriz[0][4], jogo->matriz[0][5], jogo->matriz[0][6], jogo->matriz[0][7], jogo->matriz[0][8]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[1][0], jogo->matriz[1][1], jogo->matriz[1][2], jogo->matriz[1][3], jogo->matriz[1][4], jogo->matriz[1][5], jogo->matriz[1][6], jogo->matriz[1][7], jogo->matriz[1][8]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[2][0], jogo->matriz[2][1], jogo->matriz[2][2], jogo->matriz[2][3], jogo->matriz[2][4], jogo->matriz[2][5], jogo->matriz[2][6], jogo->matriz[2][7], jogo->matriz[2][8]);
  printf("         | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d| | %d|\n", jogo->matriz[3][0], jogo->matriz[3][1], jogo->matriz[3][2], jogo->matriz[3][3], jogo->matriz[3][4], jogo->matriz[3][5], jogo->matriz[3][6], jogo->matriz[3][7], jogo->matriz[3][8]);
  printf("         +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+ +--+\n");
  printf("Parabéns! Você ajudou o Alquimista! Você fez %d movimentos\n", jogo->movimentos);
  strcpy(binario.nome, jogo->nome); //copia os valores tipo Jogador para o tipo Ranking
  binario.nivel = 3;
  binario.movimentos = jogo->movimentos;
  salvarRanking(binario);
  return 1;
}

int ** criaMatriz(int n, int m){ //aloca a matriz, primeiro com o número de linhas e depois cada linha;
  int **matriz;
  matriz = malloc(n * sizeof(int*));
  for (int i = 0; i < n; i++){
    matriz[i] = malloc(m * sizeof(int));
  }
  return matriz;
}

void liberaMatriz(int **matriz, int n){ //desaloca a matriz, primeiro cada linha e depois a matriz inteira
  for(int i = 0; i < n; i++){
    free(matriz[i]);
  }
  free(matriz);
}

void carregarJogoSalvo(Jogador *jogo, int *estadoJogo){
  int n = 4, m;
  if(jogo->matriz != NULL){ //se a matriz tiver alocada com outro jogo a libera
    liberaMatriz(jogo->matriz, n);
    jogo->matriz = NULL;
  }
  char nomeArquivo[100], extensao[] = ".potion";
  printf("Digite o nome do arquivo: ");
  fgets(nomeArquivo, 70, stdin);
  for(int i = 0; nomeArquivo[i] != '\0'; i++){ //tira o /n do nome do arquivo
    if(nomeArquivo[i] == '\n'){
      nomeArquivo[i] = '\0';
    }
  }
  strcat(nomeArquivo, extensao); //coloca o .potion no final do nome do arquivo
  FILE *arquivo = fopen(nomeArquivo, "r");
  if(arquivo == NULL){
    printf("Erro ao abrir o arquivo!\n"); //retorna se não conseguir abrir o arquivo
    return;
  }
  fscanf(arquivo, "%s", jogo->nome); //recupera as informações do arquivo
  fscanf(arquivo, " %c", &jogo->dificuldade);
  fscanf(arquivo, "%d", &jogo->movimentos);
  if(jogo->dificuldade == 'F'){ //aloca a matriz com a quantidade certa de colunas e volta para o jogo no estado que estava
    m = 5;
    jogo->matriz = criaMatriz(n, m);
    for(int j = 0; j < 5; j++){
      for(int i = 0; i < 4; i++){
        fscanf(arquivo, "%d", &jogo->matriz[i][j]);
      }
    }
    fclose(arquivo);
    *estadoJogo = jogoDificuldade1(jogo);
  }
  else if(jogo->dificuldade == 'M'){ //aloca a matriz com a quantidade certa de colunas e volta para o jogo no estado que estava
    m = 7;
    jogo->matriz = criaMatriz(n, m);
    for(int j = 0; j < 7; j++){
      for(int i = 0; i < 4; i++){
        fscanf(arquivo, "%d", &jogo->matriz[i][j]);
      }
    }
    fclose(arquivo);
    *estadoJogo = jogoDificuldade2(jogo);
  }
  else{ //aloca a matriz com a quantidade certa de colunas e volta para o jogo no estado que estava
    m = 9;
    jogo->matriz = criaMatriz(n, m);
    for(int j = 0; j < 9; j++){
      for(int i = 0; i < 4; i++){
        fscanf(arquivo, "%d", &jogo->matriz[i][j]);
      }
    }
    fclose(arquivo);
    *estadoJogo = jogoDificuldade3(jogo);
  }
}

void visualizarRanking(){
  Ranking binario;
  FILE *arquivo = fopen("ranking.rnk", "rb");
  if(arquivo == NULL){
    printf("Erro ao abrir o Ranking!\n"); //retorna se não conseguir abrir o arquivo
    return;
  }
  int posicao = 1; //posição dos jogadores salvos
  while(fread(&binario, sizeof(Ranking), 1, arquivo) == 1){ //enquanto o fread conseguir ler as informações o printf vai continuar a imprimir elas
    printf("%dº - %s\n", posicao, binario.nome);
    printf("Dificuldade: %d\n", binario.nivel);
    printf("Movimentos: %d\n\n", binario.movimentos);
    posicao++;
  }
  if(posicao == 1){
    printf("Nenhum jogador existente!\n"); //se a posição não aumentar não existe jogador no ranking
  }
  fclose(arquivo);
}

void salvarRanking(Ranking binario){
  Ranking ranking[11]; //vetor para 10 jogadores e o que sera armazenado
  Ranking temp; //vetor para trocar as posições dos jogadores
  int quantidade = 0;
  int i, j;
  FILE *arquivo = fopen("ranking.rnk", "rb");
  if (arquivo != NULL) {
    quantidade = fread(ranking, sizeof(Ranking), 10, arquivo); //se o arquivo foi aberto le até 10 jogadores
    fclose(arquivo);
  }
  ranking[quantidade] = binario; //adiciona um novo jogador ao final do vetor
  quantidade++;
  for (i = 0; i < quantidade - 1; i++) {
    for (j = 0; j < quantidade - 1 - i; j++) { //o segundo for compara posições que estão uma ao lado da outra, e o primeiro repete isso até ficar tudo certo
      if (ranking[j].movimentos > ranking[j + 1].movimentos || (ranking[j].movimentos == ranking[j + 1].movimentos && ranking[j].nivel < ranking[j + 1].nivel)) {
        temp = ranking[j];
        ranking[j] = ranking[j + 1]; //troca dois jogadores de posição se a quantidade de movimentos de um que estava na frente anteriormente for maior do que o de tras, ou se for igual e o nivel do da frente for mais facil que o de tras
        ranking[j + 1] = temp;
      }
    }
  }
  if (quantidade > 10) { //se tiver mais de 10 jogadores não vai registrar o último no arquivo
    quantidade = 10;
  }
  int posicao = 0;
  for (i = 0; i < quantidade; i++) {
    if (strcmp(ranking[i].nome, binario.nome) == 0 && ranking[i].movimentos == binario.movimentos && ranking[i].nivel == binario.nivel) { //o valor da posicao só muda se o jogador que tiver acabado de jogar for adicionado ao ranking
      posicao = i + 1;
      break;
    }
  }
  if(posicao != 0){
    printf("Você ficou na posição %d do ranking!\n", posicao);
  }
  arquivo = fopen("ranking.rnk", "wb");
  if (arquivo == NULL) {
    printf("Erro ao salvar ranking!\n"); //retorna se não conseguir abrir o arquivo
    return;
  }
  fwrite(ranking, sizeof(Ranking), quantidade, arquivo); //registra o novo ranking no arquivo
  fclose(arquivo);
}

void salvar(Jogador *jogo){
  char nomeArquivo[100], extensao[] = ".potion";
  int frascos;
  printf("Digite o nome do arquivo: ");
  fgets(nomeArquivo, 70, stdin);
  for(int i = 0; nomeArquivo[i] != '\0'; i++){ //tira o /n do nome do arquivo
    if(nomeArquivo[i] == '\n'){
      nomeArquivo[i] = '\0';
    }
  }
  strcat(nomeArquivo, extensao); //coloca o .potion no final do nome do arquivo
  FILE *arquivo = fopen(nomeArquivo, "w");
  if(arquivo == NULL){
    printf("Erro ao abrir o arquivo!\n"); //retorna se não conseguir abrir o arquivo
    return;
  }
  fputs(jogo->nome, arquivo);
  fprintf(arquivo, "\n%c\n%d\n", jogo->dificuldade, jogo->movimentos); //printa as informações no arquivo
  if(jogo->dificuldade == 'F'){
    frascos = 5;
  }
  else if(jogo->dificuldade == 'M'){
    frascos = 7;
  }
  else{
    frascos = 9;
  }
  for(int j = 0; j < frascos; j++){
    for(int i = 0; i < 4; i++){
      fprintf(arquivo, "%d ", jogo->matriz[i][j]); //printa as posições da matriz no arquivo
    }
    fprintf(arquivo, "\n");
  }
  fclose(arquivo);
}

void limpar_buffer() {
   int ch;
   while ((ch = getchar()) != '\n' && ch != EOF);
}
