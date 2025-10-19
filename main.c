#include <stdio.h>
#include <stdlib.h>

#define CODIGO_ACESSO 2025

int verificarAcesso() {
  int codigoAcesso, tentativas = 3;

  while (tentativas > 0) {
    printf("Digite o código de acesso: ");
    scanf("%d", &codigoAcesso);

    if (codigoAcesso == CODIGO_ACESSO) {
      printf("Acesso permitido.\n");
      return 1;
    } else {
      printf("Código incorreto.\n");
      tentativas--;
    }
  }

  printf("Acesso negado. Número máximo de tentativas excedido.\n");
  return 0;
}

int perguntarDistancia() {
  int distancia;
  printf("Qual a distancia que deseja percorrer? ");
  scanf("%d", &distancia);

  return distancia;
}

int perguntarPlaneta() {
  int planeta;
  printf("Escolha um planeta:\n");
  printf("1. Marte\n");
  printf("2. Jupiter\n");
  printf("3. Saturno\n");
  scanf("%d", &planeta);

  return planeta;
}

int perguntarStatusMissao() {
  int status;
  printf("Escolha o status da missão:\n");
  printf("1. Sucesso\n");
  printf("2. Fracasso\n");
  scanf("%d", &status);

  return status;
}

void simularQueimaCombustivel(int *combustivel) {
  if (*combustivel >= 50) {
    *combustivel -= 50;
    printf("Combustivel restante: %d\n", *combustivel);

    if (*combustivel == 500) {
      printf("Aviso: Combustivel em nivel critico.\n");
    } else if (*combustivel == 100) {
      printf("Aviso: Combustivel está acabando. Reabasteca imediatamente.\n");
    } else if (*combustivel == 0) {
      printf("Aviso: Combustivel esgotado. Missao abortada.\n");
    }
  } else {
    printf("Combustivel insuficiente para queima.\n");
  }
}

int calcularAnguloTrajetoria(int distancia) {
  int angulo = distancia * 0.42 + 18;
  printf("O angulo de trajetoria ideal é: %d graus\n", angulo);

  return angulo;
}

void calcularGravidadePlaneta(int planeta) {
  switch (planeta) {
  case 1:
    printf("Gravidade em Marte: 3.71 m/s²\n");
    break;
  case 2:
    printf("Gravidade em Jupiter: 24.79 m/s²\n");
    break;
  case 3:
    printf("Gravidade em Saturno: 10.44 m/s²\n");
    break;
  default:
    printf("Planeta invalido.\n");
    break;
  }
}

void registrarMissao(int missoes[], int *numMissoes) {
  int distancia = perguntarDistancia();
  int angulo = calcularAnguloTrajetoria(distancia);
  int planeta = perguntarPlaneta();
  int status = perguntarStatusMissao();

  int posicao = (*numMissoes) * 4;

  missoes[posicao] = distancia;
  missoes[posicao + 1] = angulo;
  missoes[posicao + 2] = planeta;
  missoes[posicao + 3] = status;

  (*numMissoes)++;
}

void menu(int *opcao) {
  printf("==== SISTEMA DE CONTROLE DE MISSOES ESPACIAIS ====\n\n");

  printf("1. Simular Queima de Combustivel\n");
  printf("2. Calcular Angulo de Trajetoria\n");
  printf("3. Calcular Gravidade em Planeta\n");
  printf("4. Registrar Missao\n");
  printf("5. Ver Historico de Missoes\n");
  printf("6. Sair\n");

  printf("Escolha uma opcao: ");
  scanf("%d", opcao);
}

int main() {
  int acesso = verificarAcesso();

  if (!acesso) {
    return 1;
  }

  int opcao, combustivel = 1000, missoes[40], numMissoes = 0;

  while (opcao != 6) {
    menu(&opcao);

    switch (opcao) {
    case 1:
      printf("Simulando queima de combustivel...\n");
      simularQueimaCombustivel(&combustivel);
      break;
    case 2:
      printf("Calculando angulo de trajetoria...\n");
      int distancia = perguntarDistancia();
      calcularAnguloTrajetoria(distancia);
      break;
    case 3:
      printf("Calculando gravidade em planeta...\n");
      int planeta = perguntarPlaneta();
      calcularGravidadePlaneta(planeta);
      break;
    case 4:
      printf("Registrando missao...\n");
      registrarMissao(missoes, &numMissoes);
      break;
    case 5:
      printf("Mostrando historico de missoes...\n");
      for (int i = 0; i < numMissoes; i++) {
        int posicao = i * 4;
        int distancia = missoes[posicao];
        int angulo = missoes[posicao + 1];
        int planeta = missoes[posicao + 2];
        int status = missoes[posicao + 3];

        printf("--- Missao %d ---\n", i + 1);
        printf("Distancia: %d\n", distancia);
        printf("Angulo: %d\n", angulo);
        printf("Planeta: %d\n", planeta);
        printf("Status: %s\n", status == 1 ? "Sucesso" : "Fracasso");
      }
      break;
    default:
      if (opcao != 6) {
        printf("Opcao invalida. Tente novamente.\n");
      }
      break;
    }
  }

  return 0;
}
