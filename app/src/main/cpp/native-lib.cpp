#include <jni.h>
#include "bottle_renderer.h"

static BottleRenderer renderer;

extern "C" {

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeInit(
    JNIEnv*, jobject) {
    renderer.initialize();
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeResize(
    JNIEnv*, jobject, jint width, jint height) {
    renderer.resize(width, height);
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeRender(
    JNIEnv*, jobject) {
    renderer.render();
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeRotate(
    JNIEnv*, jobject, jfloat dx, jfloat dy) {
    renderer.rotate(dx, dy);
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeSetBottle(
    JNIEnv*, jobject, jint type) {
    renderer.setBottleType(type);
}

}
