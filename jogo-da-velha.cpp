#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RESET "\x1b[0m"
#define RED "\x1b[31m"
#define BLUE "\x1b[34m"
#define YELLOW "\x1b[33m"
#define GREEN "\x1b[32m"

void delay(int num_of_seconds) {
  time_t start_time = time(NULL);

  while (time(NULL) < start_time + num_of_seconds);
}

int showStartMenu() {
  int gm;

  printf("=======JOGO DA VELHA=======\n");
  printf("1. Jogador VS IA\n");
  printf("2. Jogador VS Jogador\n");
  printf("3. Sair.\n");
  printf("============\\\\=============\n");
  printf("Escolha o Modo de Jogo: ");
  scanf("%d", &gm);
  printf("\n");

  return gm;
}



void showBoard(char board[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == 'X') {
        printf(RED " %c " RESET, board[i][j]);
      } else if (board[i][j] == 'O') {
        printf(BLUE " %c " RESET, board[i][j]);
      } else {
        printf(" %c ", board[i][j]);
      }

      if (j != 2) {
        printf("|");
      }
    }

    printf("\n");

    if (i != 2) {
    printf("---+---+---\n");
    }
  }

  return;
}



char checkWinner(char board[3][3]) {
  for (int i = 0; i < 3; i++) {

    // Rows
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0];
    }

    // Columns
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i];
    }
  }

  // Diagonal
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0];
  }


  // Diagonal
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2];
  }

  return ' ';
}



int isBoardFull(char board[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        return 0;
      }
    }
  }

  return 1;
}



void newBoard(char board[3][3]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  return;
}



int shouldPlayAgain() {
  char choice;

  printf("Deseja jogar novamente? (S / N): ");
  scanf(" %c", &choice);

  if (choice == 'N' || choice == 'n') {
    return 0;
  } else if (choice == 'S' || choice == 's') {
    return 1;
  }

  printf(RED "\n ERRO: " YELLOW "Caractere Inválido\n" RESET);
  return shouldPlayAgain();
}

int minimax(char board[3][3], int isMaximizing) {
  int x, y;

  if (checkWinner(board) == 'X') {
    return -10;
  } else if (checkWinner(board) == 'O') {
    return 10;
  } else if (isBoardFull(board)) {
    return 0;
  }

  if (isMaximizing) {
    int best_score = -1000;

    for(int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (board[i][j] == ' ') {
          board[i][j] = 'O';

          int score = minimax(board, 0);

          board[i][j] = ' ';

          best_score = score > best_score ? score : best_score;
        }
      }
    }

    return best_score;
  } else {
    int best_score = 1000;

    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (board[i][j] == ' ') {
          board[i][j] = 'X';

          int score = minimax(board, 1);

          board[i][j] = ' ';

          best_score = score < best_score ? score : best_score;
        }
      }
    }

    return best_score;
  } 
}

void findBestMove(char board[3][3], int *move_x, int *move_y) {
  int best_score = -1000;
  
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';

        int score = minimax(board, 0);
  
        if (score > best_score) {
          best_score = score;
          *move_x = i;
          *move_y = j;
        }

        board[i][j] = ' ';
      }
    }
  }
}

int findDefensiveMove(char board[3][3], char player, int *move_x, int *move_y) {
  char opponent = player == 'X' ? 'O' : 'X';

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') continue;

      board[i][j] = opponent;

      if (checkWinner(board) == opponent) {
        *move_x = i;
        *move_y = j;

        board[i][j] = ' ';

        return 1;
      }

      board[i][j] = ' ';
    }
  }

  return 0;
}

int findOffensiveMove(char board[3][3], char player, int *move_x, int *move_y) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') continue;

      board[i][j] = player;

      if (checkWinner(board) == player) {
        *move_x = i;
        *move_y = j;

        board[i][j] = ' ';

        return 1;
      }

      board[i][j] = ' ';
    }
  }

  return 0;
}

void runPlayerVsAiGame() {
  int difficulty;
  char board[3][3];
  char turn = 'X';
  int play;
  int coord_x, coord_y;
  int ai_x, ai_y;
  int game_finished;

  printf(YELLOW "Jogador contra IA\n\n" RESET);
  printf("Dificuldades:\n");
  printf(GREEN "1. Fácil\n" RESET);
  printf(YELLOW "2. Médio\n" RESET);
  printf(RED "3. Difícil\n" RESET);

  while (1) {
    printf("Escolha uma dificuldade: ");
    scanf(" %d", &difficulty);
    printf("\n");

    if (difficulty == 1 || difficulty == 2 || difficulty == 3) {
      break;
    }

    printf(YELLOW "ERRO: " RESET "Valor Inválido, Insira um número de 1 a 3.\n");
  }

  newBoard(board);

  while (1) {
    showBoard(board);

    if (turn == 'X') {
      printf(GREEN "\nSua vez (%c). Escolha uma posição (1 - 9): " RESET, turn);
  
      if (scanf(" %d", &play) != 1) {
        int c;
  
        while ((c = getchar()) != '\n' && c != EOF);
        printf(YELLOW "\nERRO:" RESET " Entrada inválida. Digite um número entre 1 e 9.\n\n");
        continue;
      }
  
      if (play < 1 || play > 9) {
        printf(YELLOW "\nERRO:" RESET " Posição deve ser entre 1 e 9.\n\n");
        continue;
      }
  
      coord_y = play % 3 == 0 ? 2 : (play % 3) - 1;
      coord_x = (play - 1) / 3;
  
      if (board[coord_x][coord_y] == ' ') {
        board[coord_x][coord_y] = turn;
      } else {
        printf(YELLOW "\nERRO:" RESET " Posição Inválida ou Ocupada.\n\n");
        continue;
      }

    } else {
      printf(GREEN "\nVez da IA...\n\n" RESET);
      delay(1);

      if (difficulty == 1) {
        if (findOffensiveMove(board, 'O', &ai_x, &ai_y)) NULL;
        else {
          do {
            ai_x = rand() % 3;
            ai_y = rand() % 3;
          } while (board[ai_x][ai_y] != ' ');
        }
      }

      if (difficulty == 2) {
        if (findOffensiveMove(board, 'O', &ai_x, &ai_y)) NULL;
        else if (findDefensiveMove(board, 'O', &ai_x, &ai_y)) NULL;
        else {
          do {
            ai_x = rand() % 3;
            ai_y = rand() % 3;
          } while (board[ai_x][ai_y] != ' ');
        } 
      }

      if (difficulty == 3) {
        findBestMove(board, &ai_x, &ai_y);
      }

      board[ai_x][ai_y] = 'O';
    }

  
    char winner = checkWinner(board);
  
    if (winner != ' ' || isBoardFull(board)) {
      showBoard(board);
  
      if (winner != ' ') {
        printf(GREEN "\nO Vencedor é %c!\n" RESET, winner);
      } else if (isBoardFull(board)) {
        printf(GREEN "\nEmpate!\n" RESET);
      }

      if (shouldPlayAgain()) {
        turn = 'X';
        newBoard(board);
        continue;
      } else {
        break;
      }
    }
  
    turn = turn == 'X' ? 'O' : 'X';
  }
}

void runPlayerVsPlayerGame() {
  char board[3][3];
  char turn = 'X';
  int play;
  int coord_x, coord_y;
  int game_finished;

  newBoard(board);

  printf(YELLOW "Jogador contra Jogador\n\n" RESET);

  while (1) {
    showBoard(board);

    printf(GREEN "\nVez do Jogador %c. Escolha uma posição (1 - 9): " RESET, turn);

    if (scanf(" %d", &play) != 1) {
      int c;

      while ((c = getchar()) != '\n' && c != EOF);
      printf(YELLOW "\nERRO:" RESET " Entrada inválida. Digite um número entre 1 e 9.\n\n");
      continue;
    }

    if (play < 1 || play > 9) {
      printf(YELLOW "\nERRO:" RESET " Posição deve ser entre 1 e 9.\n\n");
      continue;
    }

    coord_y = play % 3 == 0 ? 2 : (play % 3) - 1;
    coord_x = (play - 1) / 3;

    if (board[coord_x][coord_y] == ' ') {
      board[coord_x][coord_y] = turn;
    } else {
      printf(YELLOW "\nERRO:" RESET " Posição Inválida ou Ocupada.\n\n");
      continue;
    }

    char winner = checkWinner(board);

    if (winner != ' ' || isBoardFull(board)) {
      showBoard(board);

      if (winner != ' ') {
        printf(GREEN "\nO Vencedor é %c!\n" RESET, winner);
      } else if (isBoardFull(board)) {
          printf(GREEN "\nEmpate!\n" RESET);
      }

      if (shouldPlayAgain()) {
        newBoard(board);
        turn = 'X';
        continue;
      } else {
        break;
      }
    }

    turn = turn == 'X' ? 'O' : 'X';
  }
}



int main() {
  srand(time(NULL));

  int game_mode;
  char play_again;
  while (1) {
    game_mode = showStartMenu();

    if (game_mode == 1) {
      runPlayerVsAiGame();
    } else if (game_mode == 2) {
      runPlayerVsPlayerGame();
    } else if (game_mode == 3) {
      printf("\nObrigado por jogar! ^-^\n\n");
      break;
    } else {
      printf("Valor Inválido, escolha um valor de 1 à 3\n\n");
    }

    while (1) {
      printf("Deseja voltar ao Menu Inicial? (S / N): ");
      scanf(" %c", &play_again);
      printf("\n");

      if (play_again == 'n' || play_again == 'N' || play_again == 's' || play_again == 'S') {
        break;
      }

      printf(YELLOW "\nERRO: " RESET "Caractere Inválido.\n");
    }

    if (play_again == 'n' || play_again == 'N') {
      printf("Obrigado por jogar! ^-^\n\n");

      break;
    } else {
      continue;
    }
  }

  return 0;
}