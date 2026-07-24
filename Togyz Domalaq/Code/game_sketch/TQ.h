#pragma once
#include "Globals.h"
#include "TQPlayer.h"

class TQ {
private:
  TQPlayer* player[2];  // 2 игрока
  uint8_t numberOfHoles;
  uint8_t numberOfQumalaqsInHole;

  int8_t startHole, startSide;
  int8_t endHole, endSide;

  int8_t preStartHole, preStartSide;
  int8_t preEndHole, preEndSide;

public:
  // Конструктор
  TQ() {
    startHole = startSide = endHole = endSide = -1;
    preStartHole = preStartSide = preEndHole = preEndSide = -1;

    switch (GAMEMODE) {
      case ts:
        numberOfHoles = 9;
        numberOfQumalaqsInHole = 0;
        break;
      case tq:
        numberOfHoles = 9;
        numberOfQumalaqsInHole = 9;
        break;
      case bs:
        numberOfHoles = 5;
        numberOfQumalaqsInHole = 5;
        break;
      default:
        numberOfHoles = 9;
        numberOfQumalaqsInHole = 9;
        break;
    }

    for (uint8_t i = 0; i < 2; i++) {
      player[i] = new TQPlayer(numberOfHoles);
      for (uint8_t j = 0; j < numberOfHoles; j++) {
        player[i]->holes[j] = 0;
        player[i]->tuz[j] = false;
      }
    }

    if (GAMEMODE == ts) {
      for (uint8_t i = 0; i < 2; i++) {
        uint8_t stones = 81, j = 0;
        while (stones > 0) {
          uint8_t add = random(1, 4);      // Генерируем 1, 2 или 3
          if (stones < add) add = stones;  // Если камней меньше, выкладываем оставшиеся
          player[i]->holes[j] += add;
          stones -= add;
          j++;                // Переход к следующей лунке
          if (j == 9) j = 0;  // Если достигли конца стороны, переключаем сторону
        }
      }
    } else {
      // заполняем лунки кумалаками
      for (uint8_t i = 0; i < 2; i++) {
        for (uint8_t j = 0; j < numberOfHoles; j++) {
          player[i]->holes[j] = numberOfQumalaqsInHole;
        }
      }
    }
  }

  // Деструктор для освобождения памяти, выделенной под игроков
  ~TQ() {
    for (uint8_t i = 0; i < 2; i++) delete player[i];  // Освобождаем память для каждого игрока
  }

  // Проверка на выигрыш
  void checkWin() {
    if (player[0]->caldron == numberOfHoles * numberOfQumalaqsInHole && player[1]->caldron == numberOfHoles * numberOfQumalaqsInHole) {
      RESULT = push;
      return;
    }

    for (uint8_t i = 0; i < 2; i++) {
      if (player[i]->caldron > numberOfHoles * numberOfQumalaqsInHole && player[i]->caldron > player[1 - i]->caldron) {
        RESULT = (i == 0) ? win0side : win1side;
      }
    }
  }

  // Проверка на пустые лунки игрока в солитер
  void checkEnd() {
    if (RESULT == undefined && player[startSide]->isAtsyrauing()) RESULT = push;
  }

  void moveLogic(uint8_t currentPlayerIndex, uint8_t pressedHole) {
    uint8_t movingSide = currentPlayerIndex;                                  // устанавливаем сторону хода на сторону ходящего игрока
    uint8_t qumalaqsInHand = player[currentPlayerIndex]->holes[pressedHole];  // фиксируем кол-во кумалаков в выбранной лунке
    startHole = pressedHole;                                                  // фиксируем начало хода
    startSide = currentPlayerIndex;

    player[currentPlayerIndex]->holes[pressedHole] = 0;  // вынимаем все кумалаки из лунки
    // если кумалаков в исходной лунке больше 1, кладем 1 кумалак в эту же исходную лунку
    if (qumalaqsInHand > 1) {
      player[currentPlayerIndex]->holes[pressedHole]++;
      qumalaqsInHand--;
    }

    while (qumalaqsInHand > 0) {
      pressedHole++;                     // переходим к след лунке
      if (pressedHole == numberOfHoles)  // если след лунка на стороне противника, то =>
      {
        movingSide ^= 1;  // меняем сторону хода
        pressedHole = 0;  // перемещаемся на первую лунку при смене стороны
      }

      if (GAMEMODE != bs && player[1 - movingSide]->tuz[pressedHole])  // если лунка туздык
      {
        player[movingSide]->holes[pressedHole] = 0;
        player[1 - movingSide]->caldron++;  // то добавляем в казан
        if (GAMEMODE == ts)
          checkEnd();
        else
          checkWin();
      } else {
        player[movingSide]->holes[pressedHole]++;  // добавляем 1 кумалак в эту лунку
      }
      qumalaqsInHand--;
    }

    endHole = pressedHole;  // фиксируем конец хода
    endSide = movingSide;   // фиксируем сторону конца хода

    // действия после окончания хода игрока
    if (currentPlayerIndex != movingSide) {
      // Проверка на четное количество кумалаков в лунке противника. Если четное все кумалаки переходят в казан игрока
      if (player[movingSide]->holes[pressedHole] % 2 == 0) {
        player[currentPlayerIndex]->caldron += player[movingSide]->holes[pressedHole];
        player[movingSide]->holes[pressedHole] = 0;
        if (GAMEMODE == ts)
          checkEnd();
        else
          checkWin();
      }

      // Проверка на туздык
      if (GAMEMODE != bs                                        // если игра не Бестемше
          && player[movingSide]->holes[pressedHole] == 3        // если в конце хода на стороне противника в ячейке 3 кумалака
          && !player[currentPlayerIndex]->hasTuz()              // если игрок не имеет открытого туздыка
          && pressedHole != numberOfHoles - 1                   // если крайний кумалак попал не в 9 лунку
          && !player[1 - currentPlayerIndex]->tuz[pressedHole]  // если туздык не симметричен открытому туздыку противника
      ) {
        player[currentPlayerIndex]->tuz[pressedHole] = true;  // объявляем ячейку туздыком
        player[currentPlayerIndex]->caldron += player[movingSide]->holes[pressedHole];
        player[movingSide]->holes[pressedHole] = 0;
        if (GAMEMODE == ts)
          checkEnd();
        else
          checkWin();
      }
    }

    // Ведем счет ходов на казане противника (только для солитера)
    if (GAMEMODE == ts) {
      player[1 - currentPlayerIndex]->caldron++;
    }
  }

  void preMoveLogic(uint8_t playerSide, uint8_t pressedHole) {
    uint8_t movingSide = playerSide;
    uint8_t qumalaqsInHand = player[playerSide]->holes[pressedHole];
    preStartHole = pressedHole;
    preStartSide = playerSide;

    if (qumalaqsInHand > 1) qumalaqsInHand--;

    uint8_t holesLimit = (GAMEMODE == ts) ? 9 : numberOfHoles;

    while (qumalaqsInHand > 0) {
      pressedHole++;
      if (pressedHole == holesLimit) {
        movingSide ^= 1;
        pressedHole = 0;
      }
      qumalaqsInHand--;
    }

    preEndHole = pressedHole;
    preEndSide = movingSide;
  }

  // когда хода не остается, закидываем все оставшиеся кумалаки игроков в свои казаны
  void atsyrauLogic() {
    for (uint8_t i = 0; i < 2; i++) {
      for (uint8_t j = 0; j < numberOfHoles; j++) {
        player[i]->caldron += player[i]->holes[j];
        player[i]->holes[j] = 0;
      }
    }
    checkWin();
  }

  // Геттеры
  TQPlayer* getPlayer(uint8_t index) const {
    return player[index];  // Возвращаем указатель на игрока
  }

  uint8_t getNumberOfHoles() const {
    return numberOfHoles;
  }

  int8_t getStartHole() const {
    return startHole;
  }

  int8_t getStartSide() const {
    return startSide;
  }

  int8_t getEndHole() const {
    return endHole;
  }

  int8_t getEndSide() const {
    return endSide;
  }

  void setStartHole(uint8_t n) {
    startHole = n;
  }

  void setStartSide(uint8_t n) {
    startSide = n;
  }

  void setEndHole(uint8_t n) {
    endHole = n;
  }

  void setEndSide(uint8_t n) {
    endSide = n;
  }

  int8_t getPreStartHole() const {
    return preStartHole;
  }

  int8_t getPreStartSide() const {
    return preStartSide;
  }

  int8_t getPreEndHole() const {
    return preEndHole;
  }

  int8_t getPreEndSide() const {
    return preEndSide;
  }
};