package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.app.Activity
import android.os.Bundle
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout

class LaboratoryActivity : Activity() {

    private lateinit var bottleView: Bottle3DView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            gravity = Gravity.CENTER
            setBackgroundColor(0xFF101827.toInt())
        }

        bottleView = Bottle3DView(this)

        root.addView(
            bottleView,
            LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                0,
                1f
            )
        )

        val buttons = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER
        }

        val names = listOf(
            "Tubo",
            "Erlenmeyer",
            "Vaso"
        )

        names.forEachIndexed { index, name ->
            val button = Button(this).apply {
                text = name
                setOnClickListener {
                    bottleView.selectBottle(index)
                }
            }

            buttons.addView(
                button,
                LinearLayout.LayoutParams(
                    0,
                    LinearLayout.LayoutParams.WRAP_CONTENT,
                    1f
                )
            )
        }

        root.addView(buttons)
        setContentView(root)
    }

    override fun onResume() {
        super.onResume()
        if (::bottleView.isInitialized) bottleView.onResume()
    }

    override fun onPause() {
        if (::bottleView.isInitialized) bottleView.onPause()
        super.onPause()
    }
}
