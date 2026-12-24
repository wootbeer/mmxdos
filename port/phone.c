#include "phone.h"
#include <SDL.h>
#include <jni.h>

static jmethodID method(JNIEnv *env, jobject game, const char *name, const char *takes)
{
    jclass its = (*env)->GetObjectClass(env, game);
    jmethodID m = (*env)->GetMethodID(env, its, name, takes);

    if (!m)
        (*env)->ExceptionClear(env);
    (*env)->DeleteLocalRef(env, its);
    return m;
}

void phone_rate(int hz)
{
    JNIEnv *env = SDL_AndroidGetJNIEnv();
    jobject game = SDL_AndroidGetActivity();
    jmethodID m = method(env, game, "screenRate", "(I)V");

    if (m)
        (*env)->CallVoidMethod(env, game, m, (jint)hz);
    (*env)->DeleteLocalRef(env, game);
}

int phone_share(const char *text)
{
    JNIEnv *env = SDL_AndroidGetJNIEnv();
    jobject game = SDL_AndroidGetActivity();
    jmethodID m = method(env, game, "share", "([B)V");
    jsize n = (jsize)SDL_strlen(text);
    jbyteArray bytes = m ? (*env)->NewByteArray(env, n) : 0;

    if (bytes) {                            /* bytes: a String would want its text without mistakes */
        (*env)->SetByteArrayRegion(env, bytes, 0, n, (const jbyte *)text);
        (*env)->CallVoidMethod(env, game, m, bytes);
        (*env)->DeleteLocalRef(env, bytes);
    }
    (*env)->DeleteLocalRef(env, game);
    return bytes != 0;
}
