//===========================================================================================
//
// サウンド処理 [sound.h]
// Author : Kajino Hiyori
//
//===========================================================================================
#ifndef _SOUND_H_
#define _SOUND_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// サウンドクラス
//=============================
class CSound
{
public:
	// サウンドの種類
	typedef enum
	{
		BGM_TITLE,		// TITLE
		BGM_TUTORIAL,	// TUTORIAL
		BGM_GAME,		// GAME
		BGM_GAMECLEAR,	// GAMECLEAR
		BGM_GAMEOVER,	// GAMEOVER
		BGM_RANKING,	// RANKING
		BGM_CREDIT,		// CREDIT
		SE_BOMB,		// 爆発
		SE_DAMAGE,		// ダメージ
		SE_ATTACK_L,	// L攻撃
		SE_ATTACK_R,	// R攻撃
		SE_SWITCH_L,		// 切り替え
		SE_SWITCH_R,		// 切り替え
		SE_NON_SWITCH_L,	// 切り替え失敗
		SE_NON_SWITCH_R,	// 切り替え失敗
		SE_INVINCIBLE_L,	// 無敵
		SE_INVINCIBLE_R,	// 無敵
		SE_INVINCIBLE_B,	// 無敵
		SE_RECOVER_L,		// 回復
		SE_RECOVER_R,		// 回復
		SE_RECOVER_B,		// 回復
		SE_MOVE_L,			// 移動
		SE_MOVE_R,			// 移動
		SE_CDNORMAL,		// 通常時のカウントダウン
		SE_CDGO,			// GO!!!のカウントダウン
		SE_CDLIGHT,			// ライト引っ込み時
		SE_CDUFO_MOVE,		// カウントダウン時のUFO移動
		SE_BALLOON_L,		// ロボの吹き出し音
		SE_BALLOON_R,		// ロボの吹き出し音
		SE_MODESELECT_GAME,	// モード選択
		SE_MODESELECT_TITLE,// モード選択
		SE_WARNING,			// WARNING
		SE_SELECT,			// 選択
		SE_ENTER,			// 決定
		SOUND_LABEL_MAX,
	} SOUND_LABEL;

	// サウンド構造体
	typedef struct
	{
		const char* pFilename;	// ファイル名
		int nCntLoop;			// ループカウント
	} SOUNDINFO;

	CSound();
	~CSound();
	HRESULT Init(HWND hWnd);
	void Uninit(void);
	HRESULT Play(SOUND_LABEL label);
	void Stop(SOUND_LABEL label);
	void Stop(void);

private:
	HRESULT CheckChunk(HANDLE hFile, DWORD format, DWORD* pChunkSize, DWORD* pChunkDataPosition);
	HRESULT ReadChunkData(HANDLE hFile, void* pBuffer, DWORD dwBuffersize, DWORD dwBufferoffset);
	IXAudio2* m_pXAudio2 = NULL;								// XAudio2オブジェクトへのインターフェイス
	IXAudio2MasteringVoice* m_pMasteringVoice = NULL;			// マスターボイス
	IXAudio2SourceVoice* m_apSourceVoice[SOUND_LABEL_MAX] = {};	// ソースボイス
	BYTE* m_apDataAudio[SOUND_LABEL_MAX] = {};					// オーディオデータ
	DWORD m_aSizeAudio[SOUND_LABEL_MAX] = {};					// オーディオデータサイズ
	static SOUNDINFO m_aSoundInfo[SOUND_LABEL_MAX];					// サウンド構造体
};
#endif
