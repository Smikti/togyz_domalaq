#include "TQProcess.h"
#include "Platform.h"
#include "Globals.h"
#include "BJProcess.h"

GameMode GAMEMODE = tq;
Opponent OPPONENT = human;
Result RESULT = undefined;
AnimationMode ANIMATIONMODE = animationOff;
Premove PREMOVE = premoveOff;
uint8_t currentPlayer = 2;

Platform* platform = nullptr;
TQProcess* tq_process = nullptr;
BJProcess* bj_process = nullptr;

void setup() {
  uint32_t seed = millis();
  seed ^= analogRead(A0);
  seed ^= analogRead(A1) << 8;
  randomSeed(seed);

  platform = new Platform();
  platform->setupPins();
  tq_process = new TQProcess(*platform);
  tq_process->init(currentPlayer);
}

void changeGameState(Opponent newOpponent, GameMode newGameMode) {
  OPPONENT = newOpponent;

  // Если уходим из BJ в TQ или Bestemshe — сбрасываем currentPlayer
  if ((GAMEMODE == bj || GAMEMODE == ts) && (newGameMode == tq || newGameMode == bs)) {
    currentPlayer = 2;
  }

  // Очистить старые процессы
  if (tq_process) {
    delete tq_process;
    tq_process = nullptr;
  }
  if (bj_process) {
    delete bj_process;
    bj_process = nullptr;
  }

  GAMEMODE = newGameMode;

  if (newGameMode == bj) {
    bj_process = new BJProcess(*platform);
    bj_process->init(currentPlayer);
  } else {
    tq_process = new TQProcess(*platform);
    tq_process->init(currentPlayer);
  }
}

void blackoutForChanges() {  // выключаем индикаторы перед изменением конфигурации игры
  platform->blackoutAllIndicators();
  delay(500);
}

void handleButtonsCombinations(uint8_t pressedHole) {
  switch (pressedHole) {
    case 19:  // Reset
      if (GAMEMODE != bj) {
        blackoutForChanges();
        changeGameState(OPPONENT, GAMEMODE);
      }
      break;

    case 20:  // Togyzqumalaq
      blackoutForChanges();
      changeGameState(OPPONENT, tq);
      break;

    case 21:  // Bestemshe
      blackoutForChanges();
      changeGameState(OPPONENT, bs);
      break;

    case 22:  // BJ for 1 player
      blackoutForChanges();
      currentPlayer = 0;
      ANIMATIONMODE = animationOff;
      PREMOVE = premoveOff;
      changeGameState(human, bj);
      break;

    case 23:  // BJ for 2 player
      blackoutForChanges();
      currentPlayer = 1;
      ANIMATIONMODE = animationOff;
      PREMOVE = premoveOff;
      changeGameState(human, bj);
      break;

    case 24:  // Tasyans 1 player
      blackoutForChanges();
      currentPlayer = 0;
      changeGameState(human, ts);
      break;

    case 25:  // Tasyans 2 player
      blackoutForChanges();
      currentPlayer = 1;
      changeGameState(human, ts);
      break;

    case 26:  // Bot on/off for 1
    case 27:  // Bot on/off for 2
      if (GAMEMODE != ts && GAMEMODE != bj) {
        blackoutForChanges();
        if (OPPONENT == botOppo) {
          currentPlayer = 2;
          changeGameState(human, GAMEMODE);
        } else {
          currentPlayer = (pressedHole == 26) ? 0 : 1;
          changeGameState(botOppo, GAMEMODE);
        }
      }
      break;

    case 28:  // animation on/off
      if (GAMEMODE != bj) {
        blackoutForChanges();
        ANIMATIONMODE = (ANIMATIONMODE == animationOff) ? animationOn : animationOff;
      }
      break;

    case 29:  // premove on/off
      if (GAMEMODE != bj) {
        blackoutForChanges();
        PREMOVE = (PREMOVE == premoveOff) ? premoveOn : premoveOff;
      }
      break;
  }
}

void loop() {
  uint8_t code = 0;

  if (GAMEMODE == bj) {
    code = bj_process->loop();
  } else {
    code = tq_process->loop();
  }
  handleButtonsCombinations(code);
}
