#include <jni.h>
#include <string>

extern "C" JNIEXPORT jstring JNICALL
Java_org_example_cgrapchstd2_MainActivity_stringFromJNI(JNIEnv* env, jobject /* this */) {
    std::string hello = "Hello from native code";
    return env->NewStringUTF(hello.c_str());
}

