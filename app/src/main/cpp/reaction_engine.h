#ifndef REACTION_ENGINE_H
#define REACTION_ENGINE_H

#include <string>

enum ReactionType {
    NO_REACTION = 0,
    FOAM_REACTION = 1,
    GAS_FORMATION = 2,
    COLOR_CHANGE = 3,
    PRECIPITATE_FORMATION = 4,
    ENERGY_EFFECT = 5
};

struct ReactionResult {
    ReactionType type;
    std::string description;
    bool reactionDetected;
};

class ReactionEngine {
public:
    ReactionResult evaluate(
        const std::string& substanceA,
        const std::string& substanceB
    ) const;
};

#endif
