#ifndef PLAYER_STRATEGIES_H
#define PLAYER_STRATEGIES_H

#include <iosfwd>
#include <vector>

class Deck;
class Player;
class Territory;

/** Decision interface used by Player during the issuing-orders phase. */
class PlayerStrategy
{
public:
    PlayerStrategy() = default;
    // Game objects are passed in only when needed.
    PlayerStrategy(const PlayerStrategy &) = default;
    PlayerStrategy &operator=(const PlayerStrategy &) = default;
    virtual ~PlayerStrategy();

    friend std::ostream &operator<<(std::ostream &out, const PlayerStrategy &strategy);

    virtual PlayerStrategy *clone() const = 0;
    virtual void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) = 0;
    // Optionally queue another attack using the board after previous orders have resolved.
    virtual bool issueNextAttack(Player &player);
    virtual std::vector<Territory *> toAttack(const Player &player) const = 0;
    virtual std::vector<Territory *> toDefend(const Player &player) const = 0;
    virtual const char *name() const = 0;
};

/** Human decisions are read from standard input. */
class HumanPlayerStrategy : public PlayerStrategy
{
public:
    HumanPlayerStrategy() = default;
    HumanPlayerStrategy(const HumanPlayerStrategy &) = default;
    HumanPlayerStrategy &operator=(const HumanPlayerStrategy &) = default;
    friend std::ostream &operator<<(std::ostream &out, const HumanPlayerStrategy &strategy);

    PlayerStrategy *clone() const override;
    void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) override;
    std::vector<Territory *> toAttack(const Player &player) const override;
    std::vector<Territory *> toDefend(const Player &player) const override;
    const char *name() const override;
};

/** Stacks reinforcements on one frontline territory and attacks with any spare frontline armies. */
class AggressivePlayerStrategy : public PlayerStrategy
{
public:
    AggressivePlayerStrategy() = default;
    AggressivePlayerStrategy(const AggressivePlayerStrategy &) = default;
    AggressivePlayerStrategy &operator=(const AggressivePlayerStrategy &) = default;
    friend std::ostream &operator<<(std::ostream &out, const AggressivePlayerStrategy &strategy);

    PlayerStrategy *clone() const override;
    void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) override;
    bool issueNextAttack(Player &player) override;
    std::vector<Territory *> toAttack(const Player &player) const override;
    std::vector<Territory *> toDefend(const Player &player) const override;
    const char *name() const override;

private:
    bool attackingThisTurn = false;
};

/** Reinforces weak territories and only moves armies between owned territories. */
class BenevolentPlayerStrategy : public PlayerStrategy
{
public:
    BenevolentPlayerStrategy() = default;
    BenevolentPlayerStrategy(const BenevolentPlayerStrategy &) = default;
    BenevolentPlayerStrategy &operator=(const BenevolentPlayerStrategy &) = default;
    friend std::ostream &operator<<(std::ostream &out, const BenevolentPlayerStrategy &strategy);

    PlayerStrategy *clone() const override;
    void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) override;
    std::vector<Territory *> toAttack(const Player &player) const override;
    std::vector<Territory *> toDefend(const Player &player) const override;
    const char *name() const override;
};

/** Does nothing unless attacked, when Player changes it to aggressive. */
class NeutralPlayerStrategy : public PlayerStrategy
{
public:
    NeutralPlayerStrategy() = default;
    NeutralPlayerStrategy(const NeutralPlayerStrategy &) = default;
    NeutralPlayerStrategy &operator=(const NeutralPlayerStrategy &) = default;
    friend std::ostream &operator<<(std::ostream &out, const NeutralPlayerStrategy &strategy);

    PlayerStrategy *clone() const override;
    void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) override;
    std::vector<Territory *> toAttack(const Player &player) const override;
    std::vector<Territory *> toDefend(const Player &player) const override;
    const char *name() const override;
};

/** Captures all currently adjacent enemy territories once during issuing. */
class CheaterPlayerStrategy : public PlayerStrategy
{
public:
    CheaterPlayerStrategy() = default;
    CheaterPlayerStrategy(const CheaterPlayerStrategy &) = default;
    CheaterPlayerStrategy &operator=(const CheaterPlayerStrategy &) = default;
    friend std::ostream &operator<<(std::ostream &out, const CheaterPlayerStrategy &strategy);

    PlayerStrategy *clone() const override;
    void issueOrder(Player &player, Deck *deck, const std::vector<Player *> &players) override;
    std::vector<Territory *> toAttack(const Player &player) const override;
    std::vector<Territory *> toDefend(const Player &player) const override;
    const char *name() const override;
};

#endif
