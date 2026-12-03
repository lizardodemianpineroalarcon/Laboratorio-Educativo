package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.content.Context
import org.json.JSONObject

class MoleculeManager(context: Context) {

    private val molecules = mutableListOf<JSONObject>()

    init {
        load(context)
    }

    private fun load(context: Context) {
        try {
            val json = context.assets
                .open("molecules.json")
                .bufferedReader()
                .use { it.readText() }

            val root = JSONObject(json)
            val array = root.optJSONArray("molecules")
                ?: return

            for (i in 0 until array.length()) {
                molecules.add(array.getJSONObject(i))
            }
        } catch (exception: Exception) {
            molecules.clear()
        }
    }

    fun getAll(): List<JSONObject> {
        return molecules.toList()
    }
}
