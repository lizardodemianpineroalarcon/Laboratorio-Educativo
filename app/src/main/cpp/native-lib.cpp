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

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeSetParticleSize(
    JNIEnv*, jobject, jfloat size) {
    renderer.setParticleSize(size);
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeSetHeating(
    JNIEnv*, jobject, jboolean enabled) {
    renderer.setHeating(enabled == JNI_TRUE);
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeAddSubstance(
    JNIEnv* env,
    jobject,
    jstring category,
    jstring substance) {

    if (category == nullptr || substance == nullptr) {
        return;
    }

    const char* categoryChars =
        env->GetStringUTFChars(category, nullptr);

    const char* substanceChars =
        env->GetStringUTFChars(substance, nullptr);

    if (categoryChars == nullptr || substanceChars == nullptr) {
        if (categoryChars != nullptr) {
            env->ReleaseStringUTFChars(category, categoryChars);
        }

        if (substanceChars != nullptr) {
            env->ReleaseStringUTFChars(substance, substanceChars);
        }

        return;
    }

    renderer.addSubstance(categoryChars, substanceChars);

    env->ReleaseStringUTFChars(category, categoryChars);
    env->ReleaseStringUTFChars(substance, substanceChars);
}

JNIEXPORT void JNICALL
Java_com_lizardodemianpineroalarcon_laboratorioeducativo_BottleNative_nativeRemoveContent(
    JNIEnv*, jobject, jfloat amount) {
    renderer.removeContent(amount);
}

}
