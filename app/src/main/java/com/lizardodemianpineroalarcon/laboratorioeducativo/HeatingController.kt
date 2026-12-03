package com.lizardodemianpineroalarcon.laboratorioeducativo

import android.widget.CompoundButton

class HeatingController(
    button: CompoundButton,
    private val onHeatingChanged: (Boolean) -> Unit
) {

    var isHeating: Boolean = false
        private set

    init {
        button.setOnCheckedChangeListener { _, checked ->
            isHeating = checked
            onHeatingChanged(checked)
        }
    }

    fun disable() {
        isHeating = false
        onHeatingChanged(false)
    }
}
