#include "reaction_engine.h"

ReactionResult ReactionEngine::evaluate(
    const std::string& substanceA,
    const std::string& substanceB
) const {

    // Ejemplo educativo: bicarbonato y ácido acético.
    if (
        (substanceA == "sodium_bicarbonate" &&
         substanceB == "acetic_acid") ||

        (substanceA == "acetic_acid" &&
         substanceB == "sodium_bicarbonate")
    ) {
        return {
            FOAM_REACTION,
            "Formacion de CO2 y burbujas",
            true
        };
    }

    // Sin una regla química validada no se inventa
    // una reacción.
    return {
        NO_REACTION,
        "No hay una reaccion configurada para esta mezcla",
        false
    };
}
