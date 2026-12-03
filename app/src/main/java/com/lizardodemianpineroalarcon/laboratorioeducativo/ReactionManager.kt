package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import org.json.JSONObject

data class ReactionInfo(
    val type: String,
    val description: String,
    val products: List<String>
)

class ReactionManager(context: Context) {

    private val reactions = mutableListOf<JSONObject>()

    init {
        val json = context.assets
            .open("reactions.json")
            .bufferedReader()
            .use { it.readText() }

        val array = JSONObject(json)
            .getJSONArray("reactions")

        for (i in 0 until array.length()) {
            reactions.add(array.getJSONObject(i))
        }
    }

    fun evaluate(
        substanceA: String,
        substanceB: String
    ): ReactionInfo {

        for (reaction in reactions) {

            val reactants = reaction.getJSONArray("reactants")

            if (reactants.length() != 2) continue

            val first = reactants.getString(0)
            val second = reactants.getString(1)

            val matches =
                (first == substanceA && second == substanceB) ||
                (first == substanceB && second == substanceA)

            if (matches) {

                val productsArray =
                    reaction.getJSONArray("products")

                val products = mutableListOf<String>()

                for (i in 0 until productsArray.length()) {
                    products.add(productsArray.getString(i))
                }

                return ReactionInfo(
                    type = reaction.getString("visual"),
                    description = reaction.getString("description"),
                    products = products
                )
            }
        }

        return ReactionInfo(
            type = "no_reaction",
            description = "No hay una reacción validada para estas condiciones.",
            products = emptyList()
        )
    }
}
