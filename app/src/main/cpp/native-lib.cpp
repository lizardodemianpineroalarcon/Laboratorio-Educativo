
#include <jni.h>
#include <string>

extern "C"
JNIEXPORT jstring JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_NativeBridge_getEngineStatus(
    JNIEnv* env,
    jclass
) {
    std::string status =
        "Motor C++ preparado - Laboratorio Educativo";

    return env->NewStringUTF(status.c_str());
}
