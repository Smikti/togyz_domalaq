#pragma once
#include "BJSide.h"

class BJ {
private:
  BJSide side[2];
  // Массив возможных карт
  const uint8_t values[13] PROGMEM = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 'J', 'Q', 'K', 'A' };

  uint8_t playerSide;

  bool dealerDrawStarted = false;
  bool dealerDrawing = false;
  bool dealerDone = false;
  unsigned long lastDealerDrawTime = 0;

public:
  BJ(uint8_t playerSide)
    : playerSide(playerSide) {
    restartGame();
  }

  void restartGame() {
    dealerDrawStarted = false;
    dealerDrawing = false;
    dealerDone = false;
    lastDealerDrawTime = 0;

    for (uint8_t s = 0; s < 2; s++) {
      side[s].resetCards();
      if (s == playerSide) {
        for (uint8_t k = 0; k < 2; k++) {
          dealCard(s);
        }
      } else {
        dealCard(s);  // Дилеру 1 карта
      }
    }
  }

  void dealCard(uint8_t toPlayer) {
    uint8_t r = random(13);  // 0 до 12 включительно
    side[toPlayer].addCard(values[r]);
  }

  BJSide& getSide(uint8_t index) {
    return side[index];
  }

  void startDealerDraw() {
    dealerDrawing = true;
    dealerDone = false;
    dealerDrawStarted = true;  // вот ключевая строка
    lastDealerDrawTime = millis();
  }

  bool dealerStep() {
    if (!dealerDrawing || dealerDone) return false;

    if (millis() - lastDealerDrawTime >= 1000) {
      lastDealerDrawTime = millis();
      BJSide& dealer = side[1 - playerSide];
      uint8_t sum = dealer.getSum();
      bool soft = dealer.isSoft();

      if (sum < 17 || (sum == 17 && soft)) {
        dealCard(1 - playerSide);
      } else {
        dealerDrawing = false;
        dealerDone = true;
        return true;
      }
    }
    return false;
  }

  bool isDealerDrawing() const {
    return dealerDrawing;
  }

  bool isDealerDone() const {
    return dealerDone;
  }

  bool hasDealerDrawStarted() const {
    return dealerDrawStarted;
  }
};
