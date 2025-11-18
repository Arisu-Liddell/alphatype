#ifndef SOUND_H
#define SOUND_H

#define NOMINMAX
#include <windows.h>
#include "xaudio2.h"
#include <wrl.h>
#include <string>
#include <vector>

class Sound
{
public:
	Sound(HWND hWnd);
	Sound(const Sound&) = delete;
	Sound& operator=(const Sound&) = delete;
	~Sound();
	int LoadSound(const char* pFilename);
	void PlaySound(int index, int loopCount);
	void SetVolume(int index, float vol);
	void StopSound(int index);
	void StopSoundAll(void);
private:
	HRESULT CheckChunk(HANDLE hFile, DWORD format, DWORD* pChunkSize, DWORD* pChunkDataPosition);
	HRESULT ReadChunkData(HANDLE hFile, void* pBuffer, DWORD dwBuffersize, DWORD dwBufferoffset);
private:
	IXAudio2* g_pXAudio2;								// XAudio2オブジェクトへのインターフェイス
	IXAudio2MasteringVoice* g_pMasteringVoice;			// マスターボイス
	std::vector<IXAudio2SourceVoice*> g_apSourceVoice;	// ソースボイス
	std::vector<BYTE*> g_apDataAudio;					// オーディオデータ
	std::vector<DWORD> g_aSizeAudio;					// オーディオデータサイズ
	std::vector<std::string> g_SoundNames;				// サウンド名バッファ
};

#endif