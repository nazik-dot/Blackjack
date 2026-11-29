#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <algorithm>
#include <random>
using namespace std;

class Card {
public:
    enum rank {ACE = 1, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING};
    enum suit {CLUBS, DIAMONDS, HEARTS, SPADES};
    // перевантажуємо оператор << , щоб можна було відправити об'єкт типу Card в стандартний потік вводу
    friend ostream& operator<<(ostream& os , const Card& aCard);
    Card(rank r = ACE, suit s = SPADES, bool ifu = true);
    int GetValue() const;
    void Flip();
private:
    rank m_Rank;
    suit m_Suit;
    bool m_IsFaceUp;
};

Card::Card(rank r, suit s, bool ifu): m_Rank(r), m_Suit(s), m_IsFaceUp(ifu) {};

int Card::GetValue() const {
    // якщо карта перевернута лицем вниз то її значення дорівнює 0
    int value = 0;
    if (m_IsFaceUp) {
        // значення це число вказане на карті
        value = m_Rank;
        // значення дорівнює 10 для відкритих карт
        if (value > 10) {
            value = 10;
        }
    }
    return value;
}

void Card::Flip() {
    m_IsFaceUp = !(m_IsFaceUp);
}

class Hand {
public:
    Hand();
    virtual ~Hand();
    void Add(Card* Card);
    void Clear();
    //отримує суму очок карт у руці, присвоюючи тузу значення 1 чи 11 в залежності від ситуації
    int GetTotal() const;
protected:
    vector<Card*> m_Cards;
};

Hand::Hand() {
    m_Cards.reserve(7);
}

Hand::~Hand() {
    Clear();
}

void Hand::Add(Card* pCard) {
    m_Cards.push_back(pCard);
}

void Hand::Clear() {
    // проходить по вектору, звільняючи всю пам'ять у кучі
    vector<Card*>::iterator iter = m_Cards.begin();
    for (iter = m_Cards.begin(); iter != m_Cards.end(); ++iter) {
        delete *iter;
        *iter = 0;
    }
    m_Cards.clear();
}

int Hand::GetTotal() const {
    // якщо карт у руці немає - повертає значення 0
    if (m_Cards.empty()) {
        return 0;
    }
    // якщо перга карта має значення 0 то вона лежить рубашкою догори
    // повернути значення 0
    if (m_Cards[0]->GetValue() == 0) {
        return 0;
    }
    // знаходить суму очок у всіх карт, кожен туз дає 1 очко
    int total = 0;
    vector<Card*>::const_iterator iter;
    for (iter = m_Cards.begin(); iter != m_Cards.end(); ++iter) {
        total += (*iter)->GetValue();
    }
    // визначає чи рука тримає туз
    bool containAce = false;
    for (iter = m_Cards.begin(); iter != m_Cards.end(); ++iter) {
        if ((*iter)->GetValue() == Card::ACE) {
            containAce = true;
        }
    }
    // якщо рука тримає туз і сума доволі маленька, туз дає 11 очок
    if (containAce && total <= 11) {
        // додаємо лише 10 очок так як ми вже додали за кожен туз по одному очку
        total += 10;
    }
    return total;
}

class GenericPlayer : public Hand {
    friend ostream& operator<<(ostream& os, const GenericPlayer& aGenericPlayer);
public:
    GenericPlayer(const string& name = "");
    virtual ~GenericPlayer();
    // показує чи хоче гравець продовжувати брати карти
    virtual bool IsHitting() const = 0;
    // повертає значення якщо граіець має перебір - суму очок більшу за 21
    bool IsBusted() const;
    // оголошує що граіець має перебір
    void Bust() const;
protected:
    string m_Name;
};

GenericPlayer::GenericPlayer(const string& name) : m_Name(name) {}

GenericPlayer::~GenericPlayer() {}

bool GenericPlayer::IsBusted() const {
    return (GetTotal() > 21);
}

void GenericPlayer::Bust() const {
    cout << m_Name << " busts.\n";
}

class Player : public GenericPlayer {
public:
    Player(const string& name = "");
    virtual ~Player();
    // показує чи хоче гравець продовжувати брати карти
    virtual bool IsHitting() const;
    // оголошує чи гравець переміг
    void Win() const;
    // оголошує чи гравець програв
    void Lose() const;
    // оголошує нічию
    void Push() const;
};

Player::Player(const string& name) : GenericPlayer(name) {}

Player::~Player() {}

bool Player::IsHitting() const {
    cout << m_Name << ", do you want a hit? (Y/N): \n";
    char response;
    cin >> response;
    return (response == 'y' || response == 'Y');
}

void Player::Win() const {
    cout << m_Name << " wins.\n";
}

void Player::Lose() const {
    cout << m_Name << " loses.\n";
}

void Player::Push() const {
    cout << m_Name << " pushes.\n";
}

class House : public GenericPlayer {
public:
    House(const string& name = "House");
    virtual ~House();
    // показує чи хоче гравець продовжувати брати карти
    virtual bool IsHitting() const;
    // перевертає першу карту
    void FlipFirstCard();
};

House::House(const string& name) : GenericPlayer(name) {}

House::~House() {}

bool House::IsHitting() const {
    return (GetTotal() <= 16);
}

void House::FlipFirstCard() {
    if (!(m_Cards.empty())) {
        m_Cards[0]->Flip();
    }
    else {
        cout << "No card to flip.\n";
    }
}

class Deck : public Hand {
public:
    Deck();
    virtual ~Deck();
    // творює стандартну колоду з 52 карт
    void Populate();
    // тасує карти
    void Shuffle();
    // роздає одну карту в руку
    void Deal(Hand& aHand);
    // дає додаткові карти гравцю
    void AdditionalCards(GenericPlayer& aGenericPlayer);
};

Deck::Deck() {
    m_Cards.reserve(52);
    Populate();
}

Deck::~Deck() {}

void Deck::Populate() {
    Clear();
    // створює стандартну колоду
    for (int s = Card::CLUBS; s <= Card::SPADES; s++) {
        for (int r = Card::ACE; r <= Card::KING; r++) {
            Add(new Card(static_cast<Card::rank>(r), static_cast<Card::suit>(s)));
        }
    }
}

void Deck::Shuffle() {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(m_Cards.begin(), m_Cards.end(), g);
}

void Deck::Deal(Hand& aHand) {
    if (!m_Cards.empty()) {
        aHand.Add(m_Cards.back());
        m_Cards.pop_back();
    }
    else {
        cout << "Out of cards. Unable to deal.";
    }
}

void Deck::AdditionalCards(GenericPlayer& aGenericPlayer) {
    cout << endl;
    // роздає карти до тих пір, поки у гравця не станеться перебір чи поки він хое взяти ще одну
    while (!(aGenericPlayer.IsBusted()) && aGenericPlayer.IsHitting()) {
        Deal(aGenericPlayer);
        cout << aGenericPlayer << endl;
        if (aGenericPlayer.IsBusted()) {
            aGenericPlayer.Bust();
        }
    }
}

class Game {
public:
    Game(const vector<string>& names);
    ~Game();
    // проводить гру в blackjack
    void Play();
private:
    Deck m_Deck;
    House m_House;
    vector<Player> m_Players;
};

Game::Game(const vector<string>& names) {
    // створює вектор гравців із вектора з іменами
    vector  <string>::const_iterator pName;
    for (pName = names.begin(); pName != names.end(); ++pName) {
        m_Players.push_back(Player(*pName));
    }
    // засіваємо генератор випадкових чисел
    srand(static_cast<unsigned int>(time(0)));
    m_Deck.Populate();
    m_Deck.Shuffle();
}

Game::~Game() {}

void Game::Play() {
    // роздає кожному по дві стартові карти
    vector<Player>::iterator pPlayer;
    for (int i = 0; i < 2; ++i) {
        for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
            m_Deck.Deal(*pPlayer);
        }
        m_Deck.Deal(m_House);
    }
    // ховає першу карту дилера
    m_House.FlipFirstCard();
    // відкриває руки всіх гравців
    for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
        cout << *pPlayer << endl;
    }
    cout << m_House << endl;
    // роздає гравцям додаткові карти
    for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
        m_Deck.AdditionalCards(*pPlayer);
    }
    // показує першу карту дилера
    m_House.FlipFirstCard();
    cout << endl << m_House;
    // роздає дилеру додаткові карти
    m_Deck.AdditionalCards(m_House);
    if (m_House.IsBusted()) {
        // всі хто залишився в грі перемагають
        for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
            if (!(pPlayer->IsBusted())) {
                pPlayer->Win();
            }
        }
    }
    else {
        // порівнює суми очок всіх гравців що залишились з усмою очок дилера
        for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
            if (!(pPlayer->IsBusted())) {
                if (pPlayer->GetTotal() > m_House.GetTotal()) {
                    pPlayer->Win();
                }
                else if (pPlayer->GetTotal() < m_House.GetTotal()) {
                    pPlayer->Lose();
                }
                else {
                    pPlayer->Push();
                }
            }
        }
    }
    // очищає руки всіх гравців
    for (pPlayer = m_Players.begin(); pPlayer != m_Players.end(); ++pPlayer) {
        pPlayer->Clear();
    }
    m_House.Clear();
}

ostream& operator<<(ostream& os, const Card& aCard);
ostream& operator<<(ostream& os, const GenericPlayer& aGenericPlayer);

int main() {
    cout << "\t\tWelcome to Blackjack!\n\n";

    int numPlayers = 0;
    while (numPlayers < 1 || numPlayers > 7) {
        cout << "How many players? (1-7): ";
        cin >> numPlayers;
    }

    vector<string> names;
    string name;
    for (int i =0; i < numPlayers; ++i) {
        cout << "Enter player name: ";
        cin >> name;
        names.push_back(name);
    }
    cout << endl;
    // ігровий цикл
    Game aGame(names);
    char again = 'y';
    while (again != 'N' && again != 'n') {
        aGame.Play();
        cout << "\nDo You want to play again? (Y/N): ";
        cin >> again;
    }
    return 0;
}

// перевантажує оператор <<, щоб отримати можливість відправити об'єкт типу Card в потік cout
ostream& operator<<(ostream& os, const Card& aCard) {
    const string RANKS[] = {"0", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const string SUITS[] = {"c", "d", "h", "s"};
    if (aCard.m_IsFaceUp) {
        os << RANKS[aCard.m_Rank] << SUITS[aCard.m_Suit];
    }
    else {
        os << "XX";
    }
    return os;
}

// перевантажує оператор <<, щоб отримати можливість відправити об'єкти типу GenericPlayer в потік cout
ostream& operator<<(ostream& os, const GenericPlayer& aGenericPlayer) {
    os << aGenericPlayer.m_Name << ":\t";
    vector<Card*>::const_iterator pCard;
    if (!aGenericPlayer.m_Cards.empty()) {
        for (pCard = aGenericPlayer.m_Cards.begin(); pCard != aGenericPlayer.m_Cards.end(); ++pCard) {
            os << *(*pCard) << "\t";
        }
        if (aGenericPlayer.GetTotal() != 0) {
            os << "(" << aGenericPlayer.GetTotal() << ")";
        }
    }
    else {
        os << "<empty>";
    }
    return os;
}