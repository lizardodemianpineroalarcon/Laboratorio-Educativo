package com.lizardodemianpineroalarcon.laboratorioeducativo

enum class SubstanceKind {
    LIQUID,
    GAS,
    POWDER
}

data class LaboratorySubstance(
    val id: String,
    val name: String,
    val kind: SubstanceKind,
    val color: Int
)

class SubstanceManager {

    private val selectedSubstances =
        mutableListOf<LaboratorySubstance>()

    fun add(substance: LaboratorySubstance) {
        selectedSubstances.add(substance)
    }

    fun remove(substanceId: String) {
        selectedSubstances.removeAll {
            it.id == substanceId
        }
    }

    fun getAll(): List<LaboratorySubstance> {
        return selectedSubstances.toList()
    }

    fun clear() {
        selectedSubstances.clear()
    }
}
