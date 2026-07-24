// ВЕРХ: заменить типы на 16-битные
#define DEPTH 4

class TQBot {
private:
  uint8_t numberOfHoles;
  uint8_t** tempHole;
  bool** tempTuzdyq;
  uint8_t tempCaldron[2];
  bool hasTuz[2];

  // ---- Вспомогательные функции ----

  inline bool hasAnyMove(uint8_t player) {
    for (uint8_t j = 0; j < numberOfHoles; j++)
      if (tempHole[player][j] != 0) return true;
    return false;
  }

  inline uint16_t sumHoles(uint8_t player) {
    uint16_t s = 0;
    for (uint8_t j = 0; j < numberOfHoles; j++) s += tempHole[player][j];
    return s;
  }

  inline bool canCreateTuz(uint8_t owner, uint8_t holeIdx) {
    // нельзя последний колодец, нельзя если уже есть туздык,
    // нельзя зеркально (у соперника на этой позиции уже отмечен туздык)
    if (holeIdx == numberOfHoles - 1) return false;
    if (hasTuz[owner]) return false;
    if (tempTuzdyq[1 - owner][holeIdx]) return false; // зеркальный запрет
    return true;
  }

  void initializeTempState(TQ& game) {
    for (uint8_t i = 0; i < 2; i++) {
      for (uint8_t j = 0; j < numberOfHoles; j++) {
        tempHole[i][j] = game.getPlayer(i)->holes[j];
        tempTuzdyq[i][j] = game.getPlayer(i)->tuz[j];
      }
      tempCaldron[i] = game.getPlayer(i)->caldron;
      hasTuz[i] = game.getPlayer(i)->hasTuz();
    }
  }

  void copyState(uint8_t destHole[2][9], bool destTuz[2][9], uint8_t destCaldron[2], bool destHasTuz[2]) {
    for (uint8_t i = 0; i < 2; i++) {
      for (uint8_t j = 0; j < numberOfHoles; j++) {
        destHole[i][j] = tempHole[i][j];
        destTuz[i][j] = tempTuzdyq[i][j];
      }
      destCaldron[i] = tempCaldron[i];
      destHasTuz[i] = hasTuz[i];
    }
  }

  void restoreState(uint8_t srcHole[2][9], bool srcTuz[2][9], uint8_t srcCaldron[2], bool srcHasTuz[2]) {
    for (uint8_t i = 0; i < 2; i++) {
      for (uint8_t j = 0; j < numberOfHoles; j++) {
        tempHole[i][j] = srcHole[i][j];
        tempTuzdyq[i][j] = srcTuz[i][j];
      }
      tempCaldron[i] = srcCaldron[i];
      hasTuz[i] = srcHasTuz[i];
    }
  }

  void tempMoveLogic(uint8_t currentPlayerIndex, uint8_t pressedHole) {
    uint8_t movingSide = currentPlayerIndex;
    uint8_t qumalaqsInHand = tempHole[currentPlayerIndex][pressedHole];

    // снять все из исходной лунки
    tempHole[currentPlayerIndex][pressedHole] = 0;

    // правило "если >1 — оставь 1 в исходной"
    if (qumalaqsInHand > 1) {
      tempHole[currentPlayerIndex][pressedHole]++;
      qumalaqsInHand--;
    }

    while (qumalaqsInHand > 0) {
      pressedHole++;
      if (pressedHole == numberOfHoles) {
        movingSide ^= 1;
        pressedHole = 0;
      }

      if (tempTuzdyq[1 - movingSide][pressedHole]) {
        // попали в лунку, которая является туздыком соперника;
        // камень уходит сразу в его казан, лунка остаётся пустой
        tempHole[movingSide][pressedHole] = 0;
        tempCaldron[1 - movingSide] += 1;
      } else {
        tempHole[movingSide][pressedHole] += 1;
      }
      qumalaqsInHand--;
    }

    // последний камень лег на сторону соперника?
    if (currentPlayerIndex != movingSide) {
      // чёт — забираем
      if ((tempHole[movingSide][pressedHole] & 1) == 0) {
        tempCaldron[currentPlayerIndex] += tempHole[movingSide][pressedHole];
        tempHole[movingSide][pressedHole] = 0;
      }

      // туздык: 3 камня, разрешено правилами, и не зеркально
      if (GAMEMODE != bs &&
          tempHole[movingSide][pressedHole] == 3 &&
          canCreateTuz(currentPlayerIndex, pressedHole)) {
        tempTuzdyq[currentPlayerIndex][pressedHole] = true;
        hasTuz[currentPlayerIndex] = true;         // ВАЖНО: проставить флаг
        tempCaldron[currentPlayerIndex] += tempHole[movingSide][pressedHole];
        tempHole[movingSide][pressedHole] = 0;
      }
    }
  }

  // оценка и терминалы
  int16_t evaluate(uint8_t botIndex) {
    return (int16_t)tempCaldron[botIndex] - (int16_t)tempCaldron[1 - botIndex];
  }

  bool isGameOver() {
    // игра обычно заканчивается, когда у одной стороны ноль в лунках
    return !hasAnyMove(0) || !hasAnyMove(1) ||
           tempCaldron[0] >= 82 || tempCaldron[1] >= 82;
  }

  int16_t terminalScore(uint8_t botIndex) {
  bool side0Empty = !hasAnyMove(0);
  bool side1Empty = !hasAnyMove(1);

  uint16_t cal0 = tempCaldron[0];
  uint16_t cal1 = tempCaldron[1];

  // если у одной стороны нет ходов — остаток камней уходит в казан другой
  if (side0Empty && !side1Empty) cal1 += sumHoles(1);
  if (side1Empty && !side0Empty) cal0 += sumHoles(0);

  int16_t botCal = (botIndex == 0) ? (int16_t)cal0 : (int16_t)cal1;
  int16_t oppCal = (botIndex == 0) ? (int16_t)cal1 : (int16_t)cal0;
  return botCal - oppCal;
}


  int16_t minimax(uint8_t player, uint8_t botIndex, uint8_t depth, int16_t alpha, int16_t beta) {
    if (depth == 0 || isGameOver()) {
      // если реально терминал — досчитать финал
      if (isGameOver()) return terminalScore(botIndex);
      return evaluate(botIndex);
    }

    // если у игрока нет ходов — тоже терминал
    if (!hasAnyMove(player)) {
      return terminalScore(botIndex);
    }

    int16_t bestValue = (player == botIndex) ? INT16_MIN : INT16_MAX;

    for (uint8_t i = 0; i < numberOfHoles; i++) {
      if (tempHole[player][i] == 0) continue;

      uint8_t backupHole[2][9];
      bool    backupTuz[2][9];
      uint8_t backupCaldron[2];
      bool    backupHasTuz[2];
      copyState(backupHole, backupTuz, backupCaldron, backupHasTuz);

      tempMoveLogic(player, i);
      int16_t eval = minimax(1 - player, botIndex, depth - 1, alpha, beta);

      restoreState(backupHole, backupTuz, backupCaldron, backupHasTuz);

      if (player == botIndex) {
        if (eval > bestValue) bestValue = eval;
        if (eval > alpha) alpha = eval;
      } else {
        if (eval < bestValue) bestValue = eval;
        if (eval < beta) beta = eval;
      }

      if (beta <= alpha) break;
    }

    return bestValue;
  }

public:
  TQBot() {
    numberOfHoles = (GAMEMODE == bs) ? 5 : 9;
    tempHole = new uint8_t*[2];
    tempTuzdyq = new bool*[2];
    for (uint8_t i = 0; i < 2; i++) {
      tempHole[i] = new uint8_t[numberOfHoles]();
      tempTuzdyq[i] = new bool[numberOfHoles]();
    }
  }

  ~TQBot() {
    for (uint8_t i = 0; i < 2; i++) {
      delete[] tempHole[i];
      delete[] tempTuzdyq[i];
    }
    delete[] tempHole;
    delete[] tempTuzdyq;
  }

  // Возвращает кнопку или 0, если хода нет (конец партии)
  uint8_t botPressedHole(TQ& game, uint8_t botIndex) {
    initializeTempState(game);

    // нет доступных ходов?
    if (!hasAnyMove(botIndex)) {
      return 0; // дать внешней логике завершить игру/собрать остатки
    }

    int16_t maxEval = INT16_MIN;
    uint8_t bestMove = 255; // маркер «не найдено»

    for (uint8_t i = 0; i < numberOfHoles; i++) {
      if (tempHole[botIndex][i] == 0) continue;

      uint8_t backupHole[2][9];
      bool    backupTuz[2][9];
      uint8_t backupCaldron[2];
      bool    backupHasTuz[2];
      copyState(backupHole, backupTuz, backupCaldron, backupHasTuz);

      tempMoveLogic(botIndex, i);
      int16_t eval = minimax(1 - botIndex, botIndex, DEPTH - 1, INT16_MIN, INT16_MAX);
      restoreState(backupHole, backupTuz, backupCaldron, backupHasTuz);

      if (eval > maxEval) {
        maxEval = eval;
        bestMove = i;
      }
    }

    if (bestMove == 255) {
      // формально не должно случиться, но на всякий — вернуть «нет хода»
      return 0;
    }

    // маппинг лунки -> номер кнопки
    return ((botIndex << 3) + botIndex) + ((numberOfHoles == 9) ? 1 : 3) + bestMove;
  }
};
