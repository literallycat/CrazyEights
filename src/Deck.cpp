//
// Created by jack on 29/10/2026.
//
// 52 Card deck creation and management
#include "../include/Deck.h"

#include <algorithm>
#include <random>

Deck::Deck(const bool discard) {
    _discard = discard;
    if (!discard) {
        _generate();
        shuffle();
    }
}

Card Deck::draw() {
    if (_discard) {
        throw std::logic_error("Deck::draw() on discard pile!!");
    }
    const Card drawn = _cards.front();
    _cards.erase(_cards.begin());
    return drawn;
}

// im not using the template but i stole the shuffle code sowwy :(
void Deck::shuffle()
{
    if (_discard) {
        throw std::logic_error("Deck::shuffle() on discard pile!!");
    }
    std::random_device rd;
    std::mt19937 g(rd());
    std::ranges::shuffle(this->_cards, g);
}



bool Deck::isEmpty() const {
    if (_cards.empty()) {
        return true;
    }
    // return stops the function so this is fine
    return false;
}

Card Deck::getTopCard() const {
    if (!_discard) {
        // prevents cheating
        throw std::logic_error("Deck::getTopCard() on draw pile!!");
    }
    return _cards.front();
}

void Deck::addCard(const Card& card) {
    _cards.insert(_cards.begin(),card);
}
// flipping for switching the decks around
void Deck::flip() {
    _discard = !_discard;
}
// simple 52 card deck generation
void Deck::_generate() {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 13; ++j) {
            _cards.emplace_back(j+1,Suit::_from_integral(i));
        }
    }
}



