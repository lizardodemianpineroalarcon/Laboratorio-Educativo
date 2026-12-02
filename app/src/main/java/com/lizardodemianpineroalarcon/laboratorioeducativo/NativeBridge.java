
package com.lizardodemianpineroalarcon.laboratorioeducativo;

public class NativeBridge {

    static {
        System.loadLibrary("laboratorio");
    }

    public static native String getEngineStatus();
}
