#pragma once
#include "TQ.h"
#include "Indicator.h"
#include "BJ.h"

#define DATA_595 2              // DS
#define LATCH_595 3             // ST_CP
#define CLOCK_595 4             // SH_CP
#define CLOCK_ENABLE_PIN_165 5  // CE
#define CLOCK_165 6             // CP
#define LOAD_165 7              // PL
#define DATA_165 8              // Q7
#define BTN17 9                 // 17-button
#define BTN18 10                // 18-button

// Бит-маски для быстрого доступа
#define DATA_MASK (1 << DATA_595)
#define LATCH_MASK (1 << LATCH_595)
#define CLOCK_MASK (1 << CLOCK_595)

class Platform {
private:
  // адреса кнопок
  const uint8_t buttonAddress[16][2] PROGMEM = {
    { 0b00000001, 0b00000000 },  // кнопка 1
    { 0b00000010, 0b00000000 },  // кнопка 2
    { 0b00000100, 0b00000000 },  // кнопка 3
    { 0b00001000, 0b00000000 },  // кнопка 4
    { 0b00010000, 0b00000000 },  // кнопка 5
    { 0b00100000, 0b00000000 },  // кнопка 6
    { 0b01000000, 0b00000000 },  // кнопка 7
    { 0b10000000, 0b00000000 },  // кнопка 8
    { 0b00000000, 0b00000001 },  // кнопка 9
    { 0b00000000, 0b00000010 },  // кнопка 10 - 1
    { 0b00000000, 0b00000100 },  // кнопка 11 - 2
    { 0b00000000, 0b00001000 },  // кнопка 12 - 3
    { 0b00000000, 0b00010000 },  // кнопка 13 - 4
    { 0b00000000, 0b00100000 },  // кнопка 14 - 5
    { 0b00000000, 0b01000000 },  // кнопка 15 - 6
    { 0b00000000, 0b10000000 }   // кнопка 16 - 7
  };
  Indicator indicator[20];

  uint8_t dataForShift[40][6] = {
    { 0b11111111, 0b10000000, 0b0, 0b0, 0b0, 0b0 },  // 1
    { 0b11111111, 0b01000000, 0b0, 0b0, 0b0, 0b0 },  // 2
    { 0b11111111, 0b00100000, 0b0, 0b0, 0b0, 0b0 },  // 3
    { 0b11111111, 0b00010000, 0b0, 0b0, 0b0, 0b0 },  // 4
    { 0b11111111, 0b00001000, 0b0, 0b0, 0b0, 0b0 },  // 5
    { 0b11111111, 0b00000100, 0b0, 0b0, 0b0, 0b0 },  // 6
    { 0b11111111, 0b00000010, 0b0, 0b0, 0b0, 0b0 },  // 7
    { 0b11111111, 0b00000001, 0b0, 0b0, 0b0, 0b0 },  // 8
    { 0b11111111, 0b0, 0b10000000, 0b0, 0b0, 0b0 },  // 9
    { 0b11111111, 0b0, 0b01000000, 0b0, 0b0, 0b0 },  // 10
    { 0b11111111, 0b0, 0b00100000, 0b0, 0b0, 0b0 },  // 11
    { 0b11111111, 0b0, 0b00010000, 0b0, 0b0, 0b0 },  // 12
    { 0b11111111, 0b0, 0b00001000, 0b0, 0b0, 0b0 },  // 13
    { 0b11111111, 0b0, 0b00000100, 0b0, 0b0, 0b0 },  // 14
    { 0b11111111, 0b0, 0b00000010, 0b0, 0b0, 0b0 },  // 15
    { 0b11111111, 0b0, 0b00000001, 0b0, 0b0, 0b0 },  // 16
    { 0b11111111, 0b0, 0b0, 0b10000000, 0b0, 0b0 },  // 17
    { 0b11111111, 0b0, 0b0, 0b01000000, 0b0, 0b0 },  // 18
    { 0b11111111, 0b0, 0b0, 0b00100000, 0b0, 0b0 },  // 19
    { 0b11111111, 0b0, 0b0, 0b00010000, 0b0, 0b0 },  // 20
    { 0b11111111, 0b0, 0b0, 0b00001000, 0b0, 0b0 },  // 21
    { 0b11111111, 0b0, 0b0, 0b00000100, 0b0, 0b0 },  // 22
    { 0b11111111, 0b0, 0b0, 0b00000010, 0b0, 0b0 },  // 23
    { 0b11111111, 0b0, 0b0, 0b00000001, 0b0, 0b0 },  // 24
    { 0b11111111, 0b0, 0b0, 0b0, 0b10000000, 0b0 },  // 25
    { 0b11111111, 0b0, 0b0, 0b0, 0b01000000, 0b0 },  // 26
    { 0b11111111, 0b0, 0b0, 0b0, 0b00100000, 0b0 },  // 27
    { 0b11111111, 0b0, 0b0, 0b0, 0b00010000, 0b0 },  // 28
    { 0b11111111, 0b0, 0b0, 0b0, 0b00001000, 0b0 },  // 29
    { 0b11111111, 0b0, 0b0, 0b0, 0b00000100, 0b0 },  // 30
    { 0b11111111, 0b0, 0b0, 0b0, 0b00000010, 0b0 },  // 31
    { 0b11111111, 0b0, 0b0, 0b0, 0b00000001, 0b0 },  // 32
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b10000000 },  // 33
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b01000000 },  // 34
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00100000 },  // 35
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00010000 },  // 36
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00001000 },  // 37
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00000100 },  // 38
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00000010 },  // 39
    { 0b11111111, 0b0, 0b0, 0b0, 0b0, 0b00000001 },  // 40
  };
  void prepareDataForShift() {
    for (uint8_t i = 0; i < 40; i++) {
      dataForShift[i][0] = 0b11111111;  // гасим индикаторы
    }
    for (uint8_t i = 0; i < 20; i++) {
      if (indicator[i].getIsActive()) {  // если индикатор активный
        // устанавливаем числа на индикаторах
        if (!indicator[i].getIsReversed()) {
          if (indicator[i].getIndicatorSymbol()[0] == 0b00000011 && !indicator[i].isThreeDigits()) {
            dataForShift[i << 1][0] = 0b11111111;
          } else {
            dataForShift[i << 1][0] = indicator[i].getIndicatorSymbol()[0];
          }
          dataForShift[(i << 1) + 1][0] = indicator[i].getIndicatorSymbol()[1];
        } else {
          dataForShift[i << 1][0] = indicator[i].getIndicatorSymbol()[0];
          if (indicator[i].getIndicatorSymbol()[1] == 0b00000011 && !indicator[i].isThreeDigits()) {
            dataForShift[(i << 1) + 1][0] = 0b11111111;
          } else {
            dataForShift[(i << 1) + 1][0] = indicator[i].getIndicatorSymbol()[1];
          }
        }

        // устанавливаем десятичные точки на индикаторах
        if (indicator[i].getIsDoubleDotted()) {
          dataForShift[i << 1][0] ^= 0b1;  // Устанавливаем двойную точку
          dataForShift[(i << 1) + 1][0] ^= 0b1;
        } else if (indicator[i].getIsOneDotted()) {
          // Если индикатор является только one-dotted
          dataForShift[(i << 1) + 1][0] ^= 0b1;  // Устанавливаем одиночную точку
        }
      }
    }
  }

  void fastShiftOut(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
      if (data & (1 << i)) PORTD |= DATA_MASK;
      else PORTD &= ~DATA_MASK;

      PORTD |= CLOCK_MASK;   // CLOCK HIGH
      asm volatile("nop");   // Микрозадержка (1 такт CPU)
      PORTD &= ~CLOCK_MASK;  // CLOCK LOW
    }
    PORTD &= ~DATA_MASK;  // Гарантированный сброс DATA
  }

  uint8_t *resultDotsForShift() {
    static const uint8_t win0side9hole[6] = { 0b11111110, 0b01010101, 0b01010101, 0b01000000, 0b0, 0b1 };
    static const uint8_t win1side9hole[6] = { 0b11111110, 0b0, 0b0, 0b10101, 0b01010101, 0b01010100 };
    static const uint8_t win0side5hole[6] = { 0b11111110, 0b00000101, 0b01010100, 0b0, 0b0, 0b1 };
    static const uint8_t win1side5hole[6] = { 0b11111110, 0b0, 0b0, 0b10000, 0b01010100, 0b01000000 };
    static const uint8_t push9hole[6] = { 0b11111110, 0b01010101, 0b01010101, 0b01010101, 0b01010101, 0b01010101 };
    static const uint8_t push5hole[6] = { 0b11111110, 0b101, 0b01010100, 0b00010000, 0b01010101, 0b01000001 };

    if (GAMEMODE == tq || GAMEMODE == bj) {
      switch (RESULT) {
        case win0side: return win0side9hole;
        case win1side: return win1side9hole;
        case push: return push9hole;
        default: return nullptr;
      }
    } else if (GAMEMODE == bs) {
      switch (RESULT) {
        case win0side: return win0side5hole;
        case win1side: return win1side5hole;
        case push: return push5hole;
        default: return nullptr;
      }
    } else {  // tasyans
      return push9hole;
    }
  }

  bool isPremoveBlinkingEnabled = false;
  bool preMoveBlink(uint8_t indicatorIndex, uint8_t side, int8_t startHole, int8_t startSide, int8_t endHole, int8_t endSide) {
    unsigned long currentTime = millis();
    if (currentTime - premoveIndicatorLastBlinkTime >= 500) {
      isPremoveIndicatorOn = !isPremoveIndicatorOn;
      premoveIndicatorLastBlinkTime = currentTime;
    }

    if (isPremoveBlinkingEnabled && (PREMOVE == premoveOn) && ((side == startSide && indicatorIndex == startHole) || (side == endSide && indicatorIndex == endHole))) {
      if (isPremoveIndicatorOn)
        return true;  // мигаем только если этот индикатор — старт или конец
      else
        return false;
    }
    return true;  // Если PREMOVE отключён — всё активно
  }

  // Переменные для отслеживания времени мигания результатных точек
  unsigned long resultDotsLastBlinkTime = 0;  // Переменная для отслеживания времени мигания
  bool isResultDotsOn = true;                 // Флаг для мигания светодиодов

  // Переменные для отслеживания времени мигания подсказок предходов
  unsigned long premoveIndicatorLastBlinkTime = 0;  // Переменная для отслеживания времени мигания
  bool isPremoveIndicatorOn = false;                // Флаг для мигания светодиодов

  // для показа туза1 или туза11
  unsigned long aceBlinkTime = 0;
  bool aceTumbler = false;
  uint8_t showSumBJ(BJ &game, uint8_t shownSide, uint8_t playerSide) {
    BJSide &side = game.getSide(shownSide);

    if (!side.hasAce() || side.isBlackjack()) return side.getSum();

    bool shouldBlink = false;

    if (shownSide == playerSide) {
      // Мигаем, если дилер еще не начал добор
      shouldBlink = !game.hasDealerDrawStarted();
    } else {
      // Мигаем, если дилер еще не закончил добор
      shouldBlink = !game.isDealerDone();
    }

    if (shouldBlink) {
      unsigned long currentTime = millis();
      if (currentTime - aceBlinkTime >= 500) {
        aceBlinkTime = currentTime;
        aceTumbler = !aceTumbler;
      }
      return aceTumbler ? side.getSum() : side.getSumAce1();
    } else {
      return side.getSum();
    }
  }

  uint8_t botSide = 2;

public:
  void setBotSide(uint8_t _botSide) {
    botSide = _botSide;
  }

  void setupPins() {
    // === Настройка 74HC595 (индикаторы) ===
    pinMode(DATA_595, OUTPUT);   // DS
    pinMode(CLOCK_595, OUTPUT);  // SHCP
    pinMode(LATCH_595, OUTPUT);  // STCP

    digitalWrite(LATCH_595, HIGH);  // Защёлка неактивна

    // === Настройка 74HC165 (кнопки) ===
    pinMode(LOAD_165, OUTPUT);   // PL (инверсный вход захвата)
    pinMode(CLOCK_165, OUTPUT);  // CP (тактирование)
    pinMode(DATA_165, INPUT);    // Q7 (данные)
    pinMode(CLOCK_ENABLE_PIN_165, OUTPUT);

    digitalWrite(LOAD_165, LOW);  // Начальное состояние
    digitalWrite(CLOCK_165, LOW);
    digitalWrite(CLOCK_ENABLE_PIN_165, LOW);

    // Настройка кнопок
    pinMode(BTN17, INPUT);
    pinMode(BTN18, INPUT);

    // Настройка пинов как выходы (DDRD - регистр направления порта D)
    DDRD |= (1 << DATA_595) | (1 << LATCH_595) | (1 << CLOCK_595);
  }

  void setPremoveBlinking(bool enabled) {
    isPremoveBlinkingEnabled = enabled;
  }

  void updateIndicators(TQ &game, uint8_t currentPlayer) {
    // Сначала выключаем все индикаторы
    for (uint8_t i = 0; i < 20; i++) {
      indicator[i].update(
        0, false, false, false, false, false);
    }
    uint8_t numberOfHoles = game.getNumberOfHoles();

    int8_t startHole = game.getStartHole();
    int8_t startSide = game.getStartSide();
    int8_t endHole = game.getEndHole();
    int8_t endSide = game.getEndSide();

    int8_t preStartHole = game.getPreStartHole();
    int8_t preStartSide = game.getPreStartSide();
    int8_t preEndHole = game.getPreEndHole();
    int8_t preEndSide = game.getPreEndSide();

    TQPlayer *p0 = game.getPlayer(0);
    TQPlayer *p1 = game.getPlayer(1);

    if (OPPONENT == botOppo) {
      if (numberOfHoles == 9) {
        for (uint8_t i = 0; i < 9; i++) {
          // Обновление индикаторов для стороны 0
          indicator[i].update(
            p0->holes[i],                                                            // value
            botSide == 0,                                                            // isReversed
            p1->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 0, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 0 && i == startHole,                                        // isOneDotted
            endSide == 0 && i == endHole                                             // isDoubleDotted
          );

          // Обновление индикаторов для стороны 1
          indicator[i + 10].update(
            p1->holes[i],                                                            // value
            botSide == 1,                                                            // isReversed
            p0->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 1, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 1 && i == startHole,                                        // isOneDotted
            endSide == 1 && i == endHole                                             // isDoubleDotted
          );
        }
      }
      // If the game mode is 5 holes
      else if (numberOfHoles == 5) {
        // Correct indices for 5 holes
        for (uint8_t i = 0; i < 5; i++) {
          indicator[i + 2].update(
            p0->holes[i],                                                            // value
            botSide == 0,                                                            // isReversed
            p1->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 0, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 0 && i == startHole,                                        // isOneDotted
            endSide == 0 && i == endHole                                             // isDoubleDotted
          );
          indicator[i + 12].update(
            p1->holes[i],                                                            // value
            botSide == 1,                                                            // isReversed
            p0->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 1, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 1 && i == startHole,                                        // isOneDotted
            endSide == 1 && i == endHole                                             // isDoubleDotted
          );
        }
      }
      // Update caldrons (they are always relevant)
      indicator[9].update(
        p1->caldron,                                                        // value
        botSide == 1,                                                       // isReversed
        false,                                                              // isTuzdyq
        true,                                                               // isActive
        currentPlayer == 1 || (currentPlayer == 2 && RESULT == undefined),  // isOneDotted
        p1->caldron > 99                                                    // isDoubleDotted
      );
      indicator[19].update(
        p0->caldron,                                                        // value
        botSide == 0,                                                       // isReversed
        false,                                                              // isTuzdyq
        true,                                                               // isActive
        currentPlayer == 0 || (currentPlayer == 2 && RESULT == undefined),  // isOneDotted
        p0->caldron > 99                                                    // isDoubleDotted
      );
    } else {
      if (numberOfHoles == 9) {
        for (uint8_t i = 0; i < 9; i++) {
          // Обновление индикаторов для стороны 0
          indicator[i].update(
            p0->holes[i],                                                            // value
            currentPlayer == 1,                                                      // isReversed
            p1->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 0, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 0 && i == startHole,                                        // isOneDotted
            endSide == 0 && i == endHole                                             // isDoubleDotted
          );

          // Обновление индикаторов для стороны 1
          indicator[i + 10].update(
            p1->holes[i],                                                            // value
            currentPlayer == 0,                                                      // isReversed
            p0->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 1, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 1 && i == startHole,                                        // isOneDotted
            endSide == 1 && i == endHole                                             // isDoubleDotted
          );
        }
      }
      // If the game mode is 5 holes
      else if (numberOfHoles == 5) {
        // Correct indices for 5 holes
        for (uint8_t i = 0; i < 5; i++) {
          indicator[i + 2].update(
            p0->holes[i],                                                            // value
            currentPlayer == 1,                                                      // isReversed
            p1->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 0, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 0 && i == startHole,                                        // isOneDotted
            endSide == 0 && i == endHole                                             // isDoubleDotted
          );
          indicator[i + 12].update(
            p1->holes[i],                                                            // value
            currentPlayer == 0,                                                      // isReversed
            p0->tuz[i],                                                              // isTuzdyq
            preMoveBlink(i, 1, preStartHole, preStartSide, preEndHole, preEndSide),  // isActive
            startSide == 1 && i == startHole,                                        // isOneDotted
            endSide == 1 && i == endHole                                             // isDoubleDotted
          );
        }
      }
      // Update caldrons (they are always relevant)
      indicator[9].update(
        p1->caldron,                                                        // value
        currentPlayer == 0,                                                 // isReversed
        false,                                                              // isTuzdyq
        true,                                                               // isActive
        currentPlayer == 1 || (currentPlayer == 2 && RESULT == undefined),  // isOneDotted
        p1->caldron > 99                                                    // isDoubleDotted
      );
      indicator[19].update(
        p0->caldron,                                                        // value
        currentPlayer == 1,                                                 // isReversed
        false,                                                              // isTuzdyq
        true,                                                               // isActive
        currentPlayer == 0 || (currentPlayer == 2 && RESULT == undefined),  // isOneDotted
        p0->caldron > 99                                                    // isDoubleDotted
      );
    }
    prepareDataForShift();
  }

  void updateBJIndicators(BJ &game, uint8_t currentPlayer) {
    // Выключаем все индикаторы
    for (uint8_t i = 0; i < 20; i++) {
      indicator[i].update(0, false, false, false, false, false);
    }

    uint8_t hand0[9];
    uint8_t hand1[9];
    game.getSide(0).getHand(hand0);
    game.getSide(1).getHand(hand1);

    for (uint8_t i = 0; i < 9; i++) {
      indicator[i].update(
        hand0[i],
        currentPlayer == 1,
        false,
        hand0[i] != 0,
        currentPlayer == 0 && i == 0,
        currentPlayer == 0 && i == 1);

      indicator[i + 10].update(
        hand1[i],
        currentPlayer == 0,
        false,
        hand1[i] != 0,
        currentPlayer == 1 && i == 0,
        currentPlayer == 1 && i == 1);
    }

    // Казаны
    indicator[9].update(
      showSumBJ(game, 1, currentPlayer),
      currentPlayer == 0,
      false,
      true,
      false,
      false);

    indicator[19].update(
      showSumBJ(game, 0, currentPlayer),
      currentPlayer == 1,
      false,
      true,
      false,
      false);

    prepareDataForShift();
  }

  void displayOnLed() {
    for (uint8_t i = 0; i < 40; i++) {
      if (dataForShift[i][0] == 0b11111111) continue;

      PORTD &= ~LATCH_MASK;  // LATCH LOW
      _delay_us(50);         // Пауза перед защёлкиванием

      // Развернутый цикл для большей скорости (6 байт)
      fastShiftOut(dataForShift[i][5]);
      fastShiftOut(dataForShift[i][4]);
      fastShiftOut(dataForShift[i][3]);
      fastShiftOut(dataForShift[i][2]);
      fastShiftOut(dataForShift[i][1]);
      fastShiftOut(dataForShift[i][0]);

      _delay_us(50);        // Пауза перед защёлкиванием
      PORTD |= LATCH_MASK;  // LATCH HIGH
      _delay_us(50);        // Фиксация данных
    }

    unsigned long currentTime = millis();
    if (currentTime - resultDotsLastBlinkTime >= 500) {
      isResultDotsOn = !isResultDotsOn;       // Переключаем флаг включения светодиодов
      resultDotsLastBlinkTime = currentTime;  // Обновляем время последнего переключения
    }

    if (RESULT != undefined) {
      uint8_t *resultDots = resultDotsForShift();
      if (isResultDotsOn) {
        digitalWrite(LATCH_595, LOW);
        for (int8_t i = 5; i >= 0; i--) {
          // Включаем отображение результата
          shiftOut(DATA_595, CLOCK_595, LSBFIRST, resultDots[i]);
        }
        digitalWrite(LATCH_595, HIGH);
      }
    }
  }

  void blackoutAllIndicators() {
    for (uint8_t i = 0; i < 20; i++) {
      indicator[i].update(0, false, false, false, false, false);
    }
    prepareDataForShift();
    displayOnLed();
  }

  uint8_t getPressedButton() {
  // --- настройки ---
  const unsigned long DEBOUNCE_MS = 60;      // фильтр дребезга для одиночной кнопки
  const unsigned long COMBO_HOLD_MS = 3000;  // удержание комбинации

  // --- статические состояния ---
  static uint8_t rawPrev = 0;
  static uint8_t stable = 0;
  static uint8_t stablePrev = 0;
  static uint8_t lastDownBtn = 0;
  static unsigned long lastChangeMs = 0;

  // для комбо: какой индекс удержан 3с и ждёт отпускания
  static int8_t activeCombo = -1;

  struct ButtonCombo {
    uint8_t pattern[2];
    unsigned long pressStartTime;
    bool detected;        // стало true после 3с удержания
    uint8_t resultButton; // что вернуть
  };
  static ButtonCombo buttonCombos[] = {
    { { 0b00010000, 0b00100000 }, 0, false, 19 },  // Reset 5-5
    { { 0b00001000, 0b00010000 }, 0, false, 20 },  // Togyzqumalaq 4-4
    { { 0b00100000, 0b01000000 }, 0, false, 21 },  // Bestemshe 6-6
    { { 0b00000011, 0b00000000 }, 0, false, 22 },  // Blackjack P1 1-2
    { { 0b00000000, 0b00000110 }, 0, false, 23 },  // Blackjack P2 1-2
    { { 0b00000110, 0b00000000 }, 0, false, 24 },  // Tasyans P1 2-3
    { { 0b00000000, 0b00001100 }, 0, false, 25 },  // Tasyans P2 2-3
    { { 0b00001100, 0b00000000 }, 0, false, 26 },  // Bot P1 3-4
    { { 0b00000000, 0b00011000 }, 0, false, 27 },  // Bot P2 3-4
    { { 0b00011000, 0b00000000 }, 0, false, 28 },  // Animation 4-5
    { { 0b00000000, 0b00110000 }, 0, false, 28 },  // Animation 4-5
    { { 0b00110000, 0b00000000 }, 0, false, 29 },  // Premove 5-6
    { { 0b00000000, 0b01100000 }, 0, false, 29 },  // Premove 5-6
  };

  // --- чтение 74HC165 ---
  uint8_t incoming[2] = {0, 0};
  digitalWrite(LOAD_165, LOW);  delayMicroseconds(5);
  digitalWrite(LOAD_165, HIGH); delayMicroseconds(5);
  for (uint8_t b = 0; b < 2; b++) {
    uint8_t v = 0;
    for (int8_t bit = 7; bit >= 0; bit--) {
      digitalWrite(CLOCK_165, LOW);  delayMicroseconds(1);
      if (digitalRead(DATA_165)) v |= (1 << bit);
      digitalWrite(CLOCK_165, HIGH); delayMicroseconds(1);
    }
    incoming[b] = v;
  }

  // --- комбо: фиксируем удержание ---
  int8_t matchedCombo = -1;
  for (int8_t idx = 0; idx < (int8_t)(sizeof(buttonCombos)/sizeof(buttonCombos[0])); idx++) {
    auto &c = buttonCombos[idx];
    if (incoming[0] == c.pattern[0] && incoming[1] == c.pattern[1]) {
      matchedCombo = idx;
      if (c.pressStartTime == 0) c.pressStartTime = millis();
      else if (!c.detected && (millis() - c.pressStartTime >= COMBO_HOLD_MS)) {
        c.detected = true;
        activeCombo = idx;  // отметить активное комбо (готово к возврату после отпускания)
      }
    } else {
      c.pressStartTime = 0;
      // не сбрасываем c.detected тут — дождёмся отпускания всех кнопок и вернём один раз
    }
  }

  // --- если комбо готово и ВСЁ отпущено — вернуть комбо сразу ---
  bool allReleased = (incoming[0] == 0 && incoming[1] == 0 &&
                      digitalRead(BTN17) == LOW && digitalRead(BTN18) == LOW);
  if (activeCombo >= 0 && allReleased) {
    uint8_t result = buttonCombos[activeCombo].resultButton;
    // сбросить все флаги комбо
    for (auto &c : buttonCombos) c.detected = false;
    activeCombo = -1;
    // также сбросим одиночные состояния, чтобы не дублировать
    rawPrev = stable = stablePrev = lastDownBtn = 0;
    lastChangeMs = millis();
    return result;
  }

  // --- определяем текущую "сырую" одиночную кнопку (1..18) либо 0 ---
  uint8_t candidate = 0;
  for (uint8_t i = 0; i < 16; i++) {
    if (buttonAddress[i][0] == incoming[0] && buttonAddress[i][1] == incoming[1]) { candidate = i + 1; break; }
  }
  if (digitalRead(BTN17) == HIGH) candidate = 17;
  if (digitalRead(BTN18) == HIGH) candidate = 18;

  // --- дебаунс одиночной кнопки ---
  unsigned long now = millis();
  if (candidate != rawPrev) { rawPrev = candidate; lastChangeMs = now; }
  if (now - lastChangeMs >= DEBOUNCE_MS) {
    stablePrev = stable;
    stable = candidate;
    if (stable != 0) lastDownBtn = stable;
  }

  // --- одно событие на отпускание одиночной кнопки ---
  if (stablePrev != 0 && stable == 0) {
    uint8_t ret = lastDownBtn;
    lastDownBtn = 0;
    return ret;
  }

  return 0;
}

};