class Animation {
private:
  TQ* game = nullptr;
  Platform* platform = nullptr;

  bool running = false;
  unsigned long lastStepTime = 0;
  const uint16_t delayMs = 500;

  uint8_t currentPlayer;
  uint8_t pressedHole;
  uint8_t movingSide;
  uint8_t qumalaqsInHand;

  enum Phase {
    PhaseNone,
    PhaseDistribute,
    PhasePostProcess,
    PhaseDone
  } phase = PhaseNone;

public:
  void setPlatform(Platform* p) {
    platform = p;
  }
  void setGame(TQ* g) {
    game = g;
  }

  bool isRunning() const {
    return running;
  }

  void startMove(uint8_t playerIndex, uint8_t hole) {
    currentPlayer = playerIndex;
    pressedHole = hole;
    movingSide = playerIndex;
    qumalaqsInHand = game->getPlayer(currentPlayer)->holes[pressedHole];

    game->setStartHole(pressedHole);
    game->setStartSide(currentPlayer);
    game->getPlayer(currentPlayer)->holes[pressedHole] = 0;

    if (qumalaqsInHand > 1) {
      game->getPlayer(currentPlayer)->holes[pressedHole]++;
      qumalaqsInHand--;
    }

    // 🔍 Определяем endHole и endSide заранее (симулируем путь)
    uint8_t tempHole = pressedHole;
    uint8_t tempSide = movingSide;
    uint8_t tempQumalaqs = qumalaqsInHand;
    uint8_t holesLimit = game->getNumberOfHoles();

    while (tempQumalaqs > 0) {
      tempHole++;
      if (tempHole == holesLimit) {
        tempSide ^= 1;
        tempHole = 0;
      }
      tempQumalaqs--;
    }

    game->setEndHole(tempHole);
    game->setEndSide(tempSide);

    running = true;
    phase = PhaseDistribute;
    lastStepTime = millis();

    platform->updateIndicators(*game, currentPlayer);
  }

  void step() {
    if (!running || millis() - lastStepTime < delayMs) return;
    lastStepTime = millis();

    switch (phase) {
      case PhaseDistribute:
        stepDistribution();
        break;
      case PhasePostProcess:
        stepPostProcess();
        break;
      case PhaseDone:
        running = false;
        break;
      default:
        break;
    }
  }

private:
  void stepDistribution() {
    if (qumalaqsInHand == 0) {
      game->setEndHole(pressedHole);
      game->setEndSide(movingSide);
      phase = PhasePostProcess;
      return;
    }

    // Move to next hole
    pressedHole++;
    if (pressedHole == game->getNumberOfHoles()) {
      movingSide ^= 1;
      pressedHole = 0;
    }

    // If into opponent's tuz
    if (game->getPlayer(1 - movingSide)->tuz[pressedHole]) {
      game->getPlayer(movingSide)->holes[pressedHole] = 0;
      game->getPlayer(1 - movingSide)->caldron++;
      if (GAMEMODE == ts)
        game->checkEnd();
      else
        game->checkWin();
    } else {
      game->getPlayer(movingSide)->holes[pressedHole]++;
    }

    qumalaqsInHand--;
    platform->updateIndicators(*game, currentPlayer);
  }

  void stepPostProcess() {
    if (currentPlayer != movingSide) {
      uint8_t stones = game->getPlayer(movingSide)->holes[pressedHole];

      // Если чётное — забираем в казан
      if ((stones & 1) == 0) {
        game->getPlayer(currentPlayer)->caldron += stones;
        game->getPlayer(movingSide)->holes[pressedHole] = 0;

        if (GAMEMODE == ts)
          game->checkEnd();
        else
          game->checkWin();
      }

      // Проверка на туздык
      bool canMakeTuz = (GAMEMODE != bs && stones == 3 && !game->getPlayer(currentPlayer)->hasTuz() && pressedHole != (game->getNumberOfHoles() - 1));

      if (GAMEMODE != ts) {
        canMakeTuz = canMakeTuz && !game->getPlayer(1 - currentPlayer)->tuz[pressedHole];
      }

      if (canMakeTuz) {
        game->getPlayer(currentPlayer)->tuz[pressedHole] = true;
        game->getPlayer(currentPlayer)->caldron += game->getPlayer(movingSide)->holes[pressedHole];
        game->getPlayer(movingSide)->holes[pressedHole] = 0;

        if (GAMEMODE == ts)
          game->checkEnd();
        else
          game->checkWin();
      }
    }

    // Только для солитера — каждый ход оппонента
    if (GAMEMODE == ts) game->getPlayer(1 - currentPlayer)->caldron++;

    platform->updateIndicators(*game, currentPlayer);
    phase = PhaseDone;
  }
};
