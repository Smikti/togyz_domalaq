#include "Platform.h"
#include "TQ.h"
#include "Globals.h"
#include "TQBot.h"
#include "Animation.h"

class TQProcess {
public:
  TQProcess(Platform &p)
    : platform(p) {
    animation.setPlatform(&p);
  }
  ~TQProcess() {
    delete game;
    delete bot;
  }

  void init(uint8_t _currentPlayer) {
    delete game;
    delete bot;
    game = nullptr;
    bot = nullptr;

    oncePressedHole = 0;
    currentPlayer = _currentPlayer;
    botSide = 1 - _currentPlayer;
    RESULT = undefined;

    game = new TQ();

    if (OPPONENT == botOppo) {
      bot = new TQBot();
    }

    animation.setGame(game);

    if (OPPONENT == botOppo) platform.setBotSide(botSide);
  }

  uint8_t loop() {
    if (animation.isRunning()) return loopAnimation();

    platform.displayOnLed();

    if (RESULT == undefined) {
      if (game->getPlayer(currentPlayer)->isAtsyrauing() && currentPlayer != 2) {
        return loopAtsyrauCheck();
      }

      platform.updateIndicators(*game, currentPlayer);

      if (isBotTurn()) return loopBot();

      if (PREMOVE == premoveOn) return loopPremove();

      return loopPlayerMove();
    }

    return loopFinished();
  }

private:
  TQ *game = nullptr;
  TQBot *bot = nullptr;
  Platform &platform;
  Animation animation;

  uint8_t currentPlayer;
  uint8_t botSide;

  uint8_t oncePressedHole = 0;

  bool prepareMove(uint8_t &pressedHole) {
    // Защита от "системных" кнопок и нуля
    if (pressedHole == 0 || pressedHole > 18) return false;

    bool valid = false;

    // Определяем игрока, если ещё не установлен
    if (currentPlayer == 2 && OPPONENT == human) {
      switch (GAMEMODE) {
        case tq:
          if (pressedHole < 10) {
            currentPlayer = 0;
            valid = true;
          } else if (pressedHole < 19) {  // 10–18
            currentPlayer = 1;
            pressedHole -= 9;
            valid = true;
          }
          break;

        case bs:
          if (pressedHole > 2 && pressedHole < 8) {
            currentPlayer = 0;
            pressedHole -= 2;
            valid = true;
          } else if (pressedHole > 11 && pressedHole < 17) {
            currentPlayer = 1;
            pressedHole -= 11;
            valid = true;
          }
          break;
      }
    } else {
      switch (GAMEMODE) {
        case tq:
        case ts:
          if (currentPlayer == 0 && pressedHole < 10) {
            valid = true;
          } else if (currentPlayer == 1 && pressedHole >= 10 && pressedHole < 19) {
            pressedHole -= 9;
            valid = true;
          }
          break;
        case bs:
          if (currentPlayer == 0 && pressedHole > 2 && pressedHole < 8) {
            pressedHole -= 2;
            valid = true;
          } else if (currentPlayer == 1 && pressedHole > 11 && pressedHole < 17) {
            pressedHole -= 11;
            valid = true;
          }
          break;
      }
    }

    // Если выбор некорректный
    if (!valid) return false;

    // Проверка на пустую лунку
    if (game->getPlayer(currentPlayer)->holes[pressedHole - 1] == 0) return false;

    return true;
  }

  void premoveProcess(uint8_t pressedHole) {
    if (!prepareMove(pressedHole)) return;

    game->preMoveLogic(currentPlayer, pressedHole - 1);

    platform.setPremoveBlinking(true);  // 🟢 Включаем мигание при первом нажатии
  }

  void moveProcess(uint8_t pressedHole) {
    if (!prepareMove(pressedHole)) return;
    //Выполняем ход
    if (ANIMATIONMODE == animationOn)
      animation.startMove(currentPlayer, pressedHole - 1);
    else
      game->moveLogic(currentPlayer, pressedHole - 1);

    // Смена игрока только если это не солитер
    if (GAMEMODE != ts) currentPlayer ^= 1;

    if (PREMOVE == premoveOn) platform.setPremoveBlinking(false);
  }

  uint8_t loopAnimation() {
    animation.step();
    platform.displayOnLed();  // обязательно каждый кадр
    return 0;
  }

  uint8_t loopAtsyrauCheck() {
    if (GAMEMODE == ts) {
      RESULT = push;
    } else {
      game->atsyrauLogic();
    }

    platform.updateIndicators(*game, currentPlayer);
    return 0;
  }

  bool isBotTurn() {
    return (GAMEMODE != ts && currentPlayer == botSide && OPPONENT == botOppo);
  }

  uint8_t loopBot() {
    if (bot == nullptr) {
      bot = new TQBot();  // создаем, если еще не создан
    }

    uint8_t pressedHole = bot->botPressedHole(*game, botSide);

    moveProcess(pressedHole);
    return pressedHole;
  }

  uint8_t loopPremove() {
    uint8_t pressedHole = platform.getPressedButton();

    if (oncePressedHole == 0 && pressedHole != 0) {
      oncePressedHole = pressedHole;
      premoveProcess(pressedHole);
      return pressedHole;
    } else if (oncePressedHole == pressedHole && pressedHole != 0) {
      moveProcess(pressedHole);
      oncePressedHole = 0;
      return pressedHole;
    } else if (pressedHole != 0 && pressedHole != oncePressedHole) {
      oncePressedHole = pressedHole;
      premoveProcess(pressedHole);
      return pressedHole;
    }

    return 0;
  }

  uint8_t loopPlayerMove() {
    uint8_t pressedHole = platform.getPressedButton();
    if (pressedHole > 18) return pressedHole;

    if (pressedHole != 0) {
      moveProcess(pressedHole);
    }
    return pressedHole;
  }

  uint8_t loopFinished() {
    if (GAMEMODE != ts) currentPlayer = 2;
    oncePressedHole = 0;

    platform.updateIndicators(*game, currentPlayer);

    uint8_t pressedHole = platform.getPressedButton();
    return pressedHole;
  }
};