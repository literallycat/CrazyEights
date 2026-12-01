//
// Created by jack on 07/11/2026.
//
// Main gameplay loop of the game
#include "../include/GameState.h"

#include <algorithm>
#include <iostream>


// im trying the best to make it portable >.< even though i dont need to.....
void GameState::runTurn(Player& player) {
     if (_deck.isEmpty()) {
         swapDecks();
    }
    std::list<Card> playableCards;
    const auto discardCard = _discard.getTopCard();
    // pre-calculate valid card placements
    do {
        for (auto card: player.getCards()) {
            if (discardCard.getSuit() == card.getSuit() || discardCard.getVal() == card.getVal() || card.getVal() == 8) {
                playableCards.push_back(card);
            }
        }
        if (playableCards.empty()) {
            player.mustDraw(_discard.getTopCard());
            if (_deck.isEmpty()) {
                // draw deck is empty! swap them
                swapDecks();
            }
            player.drawCard(&_deck);
        }
    } while (playableCards.empty());
    bool validSelection = false;
    do {
        // if the player's card is valid
        if (Card chosen = player.chooseCard(_discard.getTopCard()); std::ranges::contains(playableCards, chosen)) {
            validSelection = true;
            if (chosen.getVal() == 8) {
                const Suit suit = declareNewSuit();
                _discard.addCard(Card(8,suit));
            }
            else {
                _discard.addCard(chosen);
            }
            player.removeCard(chosen);
        }
    } while (!validSelection);
    if (player.getCards().empty()) {
        // player won
        doScoring(player);
        this->playerWon(player);
    }

}

// the draw deck becomes the discard
void GameState::swapDecks() {
    std::swap(_deck, _discard);
    _deck.flip();
    _discard.flip();
    const Card discardCard = _deck.draw();
    _discard.addCard(discardCard);
    _deck.shuffle();
}
// constructor / inital drawing
GameState::GameState(const std::list<Player>& players) : _deck(false), _discard(true) {
    this->_players = players;
    const int NumOfPlayers = players.size();
    for (auto& player: _players) {
        if (NumOfPlayers == 2) {
            player.drawCard(&_deck, 7);
        } else {
            player.drawCard(&_deck, 5);
        }
    }
    _discard.addCard(_deck.draw());
}
// the main program only needs to call this once for everything to start!
void GameState::mainLoop() {
    while (true) {
        for (Player& player : _players) {
            runTurn(player);
        }
    }
}

Card GameState::getTopCard() const {
    return _discard.getTopCard();
}
// each player keeps track of its own score and reports back to GameState
int GameState::doScoring(Player& player) {
    int playerScore =0;
    for (auto players: _players) {
        if (players.getName() == player.getName()) {
            continue;
        }
        playerScore += players.getHandScore();
    }
    player.setScore(player.getPlayerScore() + playerScore);
    return playerScore;
}

