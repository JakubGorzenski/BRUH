#include <xaudio2.h>

#define SAMPLES 44100

#define err(x) hr = x;\
if(FAILED(hr)) return hr;

sint init_audio() {
    HRESULT hr;
    err(CoInitializeEx(nullptr, COINIT_MULTITHREADED));

    IXAudio2* xA2;
    err(XAudio2Create(&xA2, 0, XAUDIO2_DEFAULT_PROCESSOR));

    IXAudio2MasteringVoice* MV;
    err(xA2->lpVtbl->CreateMasteringVoice(xA2, &MV, 1, SAMPLES, 0, NULL, NULL, AudioCategory_GameEffects));

    IXAudio2SourceVoice* SV;
    err(xA2->lpVtbl->CreateSourceVoice(xA2, &SV,
            &(WAVEFORMATEX){WAVE_FORMAT_IEEE_FLOAT, 1, SAMPLES, 4 * SAMPLES, 4, 32, 0},
            0, 1.0, NULL, NULL, NULL)); //  add callback?

    static UINT32 op_set = 0;

    SV->lpVtbl->Start(SV, 0, op_set);
    xA2->lpVtbl->CommitChanges(xA2, op_set++);

    static float audio[44100] = {};
    for(sint i = 0; i < 44100; i++) {
        audio[i] = MathSin(i/44.0) * 0.1;
    }

    SV->lpVtbl->SubmitSourceBuffer(SV, &(XAUDIO2_BUFFER){
        0,
        44100,
        (BYTE*)audio,
        0, 0,
        0, 0, 0,
        NULL
    }, NULL);

    return 0;
}
