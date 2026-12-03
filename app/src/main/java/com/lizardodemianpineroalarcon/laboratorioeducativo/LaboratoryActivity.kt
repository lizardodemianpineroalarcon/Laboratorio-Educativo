package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.app.Activity
import android.os.Bundle
import android.graphics.Color
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.LinearLayout
import android.widget.FrameLayout
import android.widget.SeekBar
import android.widget.TextView
import android.widget.Toast

class LaboratoryActivity : Activity() {

    private lateinit var bottleView: Bottle3DView
    private lateinit var statusText: TextView
    private lateinit var heatButton: Button
    private lateinit var sizeText: TextView

    private var heating = false
    private var particleSize = 50

    private val labBackground = Color.rgb(16, 24, 39)
    private val panel = Color.rgb(30, 43, 62)
    private val accent = Color.rgb(45, 130, 180)
    private val white = Color.WHITE

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(10), dp(10), dp(10), dp(10))
            setBackgroundColor(labBackground)
        }

        val title = TextView(this).apply {
            text = "🧪 LABORATORIO EDUCATIVO"
            textSize = 21f
            setTextColor(white)
            gravity = Gravity.CENTER
            setPadding(0, dp(8), 0, dp(12))
        }

        root.addView(title)

        // CATÁLOGOS SUPERIORES
        val catalogScroll = android.widget.HorizontalScrollView(this)

        val catalogRow = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
        }

        val categories = listOf(
            "⚛️ Átomos",
            "🧬 Moléculas",
            "🧪 Ácidos",
            "⚪ Polvos",
            "🍒 Ingredientes",
            "💧 Agua",
            "☠️ Tóxicos"
        )

        categories.forEach { category ->
            val button = createButton(category)

            button.setOnClickListener {
                showCatalog(category)
            }

            catalogRow.addView(
                button,
                LinearLayout.LayoutParams(
                    dp(125),
                    dp(48)
                ).apply {
                    setMargins(dp(3), dp(3), dp(3), dp(3))
                }
            )
        }

        catalogScroll.addView(catalogRow)

        root.addView(
            catalogScroll,
            LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                dp(58)
            )
        )

        // ESTADO DE LA SIMULACIÓN
        statusText = TextView(this).apply {
            text = "Selecciona una sustancia para comenzar"
            textSize = 13f
            setTextColor(Color.rgb(125, 211, 252))
            gravity = Gravity.CENTER
            setPadding(0, dp(5), 0, dp(5))
        }

        root.addView(statusText)

        // ZONA CENTRAL
        val simulationArea = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            setBackgroundColor(panel)
            gravity = Gravity.CENTER
        }

        bottleView = Bottle3DView(this)

        simulationArea.addView(
            bottleView,
            LinearLayout.LayoutParams(
                0,
                LinearLayout.LayoutParams.MATCH_PARENT,
                1f
            )
        )

        // CONTROLES LATERALES
        val controls = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setPadding(dp(5), dp(5), dp(5), dp(5))
        }

        val sizeTitle = TextView(this).apply {
            text = "Tamaño"
            textSize = 12f
            setTextColor(white)
            gravity = Gravity.CENTER
        }

        controls.addView(sizeTitle)

        val sizeSeekBar = SeekBar(this).apply {
            max = 100
            progress = particleSize
            rotation = -90f
            progressTintList =
                android.content.res.ColorStateList.valueOf(
                    Color.rgb(56, 189, 248)
                )
            thumbTintList =
                android.content.res.ColorStateList.valueOf(white)
        }

        controls.addView(
            sizeSeekBar,
            LinearLayout.LayoutParams(dp(145), dp(45))
        )

        sizeText = TextView(this).apply {
            text = "$particleSize%"
            textSize = 12f
            setTextColor(white)
            gravity = Gravity.CENTER
        }

        controls.addView(sizeText)

        sizeSeekBar.setOnSeekBarChangeListener(
            object : SeekBar.OnSeekBarChangeListener {

                override fun onProgressChanged(
                    seekBar: SeekBar?,
                    progress: Int,
                    fromUser: Boolean
                ) {
                    particleSize = progress
                    sizeText.text = "$progress%"
                    statusText.text =
                        "Tamaño visual: $progress%"
                }

                override fun onStartTrackingTouch(
                    seekBar: SeekBar?
                ) {}

                override fun onStopTrackingTouch(
                    seekBar: SeekBar?
                ) {}
            }
        )

        // PAPELERA
        val trashButton = createButton("🗑️")

        trashButton.setOnClickListener {
            Toast.makeText(
                this,
                "La conexión de la papelera con la mezcla se implementará en el motor 3D",
                Toast.LENGTH_SHORT
            ).show()
        }

        controls.addView(
            trashButton,
            LinearLayout.LayoutParams(
                dp(65),
                dp(48)
            )
        )

        // CALENTAMIENTO
        heatButton = createButton("🔥 OFF")

        heatButton.setOnClickListener {
            heating = !heating

            heatButton.text =
                if (heating) "🔥 ON" else "🔥 OFF"

            heatButton.setBackgroundColor(
                if (heating) Color.rgb(190, 55, 45)
                else accent
            )

            statusText.text =
                if (heating) "Calentamiento simulado activado"
                else "Calentamiento simulado desactivado"
        }

        controls.addView(
            heatButton,
            LinearLayout.LayoutParams(
                dp(75),
                dp(48)
            )
        )

        simulationArea.addView(
            controls,
            LinearLayout.LayoutParams(
                dp(100),
                LinearLayout.LayoutParams.MATCH_PARENT
            )
        )

        root.addView(
            simulationArea,
            LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                0,
                1f
            )
        )

        // SELECTOR INFERIOR DE RECIPIENTES
        val bottleTitle = TextView(this).apply {
            text = "RECIPIENTES"
            textSize = 14f
            setTextColor(white)
            gravity = Gravity.CENTER
            setPadding(0, dp(10), 0, dp(5))
        }

        root.addView(bottleTitle)

        val bottleButtons = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER
        }

        val bottles = listOf(
            "🧪 Tubo",
            "⚗️ Erlenmeyer",
            "🥛 Vaso"
        )

        bottles.forEachIndexed { index, name ->
            val button = createButton(name)

            button.setOnClickListener {
                bottleView.selectBottle(index)
                statusText.text =
                    "Recipiente seleccionado: ${bottles[index]}"
            }

            bottleButtons.addView(
                button,
                LinearLayout.LayoutParams(
                    0,
                    dp(52),
                    1f
                ).apply {
                    setMargins(dp(2), 0, dp(2), 0)
                }
            )
        }

        root.addView(bottleButtons)

        setContentView(root)
    }

    private fun createButton(label: String): Button {
        return Button(this).apply {
            text = label
            textSize = 12f
            setTextColor(white)
            isAllCaps = false
            setBackgroundColor(accent)
            minHeight = 0
            minimumHeight = 0
            setPadding(dp(4), dp(4), dp(4), dp(4))
        }
    }

    private fun showCatalog(category: String) {
        val substances = when {
            category.contains("Átomos") -> listOf(
                "Hidrógeno (H)",
                "Helio (He)",
                "Carbono (C)",
                "Oxígeno (O)",
                "Sodio (Na)",
                "Hierro (Fe)",
                "Cobre (Cu)",
                "Azufre (S)",
                "Uranio (U)"
            )

            category.contains("Moléculas") -> listOf(
                "Agua (H₂O)",
                "Dióxido de carbono (CO₂)",
                "Oxígeno (O₂)",
                "Nitrógeno (N₂)",
                "Metano (CH₄)",
                "Glucosa (C₆H₁₂O₆)"
            )

            category.contains("Ácidos") -> listOf(
                "Ácido cítrico",
                "Ácido acético",
                "Ácido carbónico",
                "Ácido clorhídrico (información educativa)"
            )

            category.contains("Polvos") -> listOf(
                "Azúcar",
                "Sal",
                "Arena",
                "Almidón"
            )

            category.contains("Ingredientes") -> listOf(
                "Leche",
                "Cereza",
                "Almendra",
                "Manzana",
                "Azúcar",
                "Sal"
            )

            category.contains("Agua") -> listOf(
                "Agua"
            )

            else -> listOf(
                "Información educativa sobre sustancias tóxicas",
                "Símbolos de advertencia",
                "Riesgos y prevención"
            )
        }

        val content = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(16), dp(8), dp(16), dp(8))
        }

        val scroll = android.widget.ScrollView(this)
        val list = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
        }

        substances.forEach { substance ->
            val item = createButton(substance)

            item.setOnClickListener {
                statusText.text =
                    "Seleccionado: $substance"

                Toast.makeText(
                    this,
                    "$substance: la conexión con la simulación se implementará en la siguiente etapa",
                    Toast.LENGTH_SHORT
                ).show()
            }

            list.addView(
                item,
                LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.MATCH_PARENT,
                    dp(52)
                ).apply {
                    setMargins(0, dp(3), 0, dp(3))
                }
            )
        }

        scroll.addView(list)
        content.addView(
            scroll,
            LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                dp(350)
            )
        )

        android.app.AlertDialog.Builder(this)
            .setTitle(category)
            .setView(content)
            .setPositiveButton("Cerrar", null)
            .show()
    }

    private fun dp(value: Int): Int {
        return (value * resources.displayMetrics.density).toInt()
    }

    override fun onResume() {
        super.onResume()
        if (::bottleView.isInitialized) {
            bottleView.onResume()
        }
    }

    override fun onPause() {
        if (::bottleView.isInitialized) {
            bottleView.onPause()
        }
        super.onPause()
    }
}
