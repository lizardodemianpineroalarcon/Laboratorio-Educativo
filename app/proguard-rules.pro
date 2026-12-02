
# Mantener las clases JNI utilizadas desde C++
-keepclasseswithmembernames class * {
    native <methods>;
}

# Conservar los métodos nativos
-keepclasseswithmembernames class * {
    native <methods>;
}

# Conservar las clases utilizadas mediante reflexión
-keepattributes *Annotation*
-keepattributes Signature
-keepattributes InnerClasses
-keepattributes EnclosingMethod

# Mantener los nombres de las clases de la aplicación
-keep class com.lizardodemianpineroalarcon.laboratorioeducativo.** {
    *;
}

# Mantener las interfaces nativas
-keep class com.lizardodemianpineroalarcon.laboratorioeducativo.NativeBridge {
    *;
}
