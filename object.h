//==========================================
// 
// オブジェクト処理[object.h]
// Author : Kajino Hiyori _Create2026/05/08
// 
//==========================================
#ifndef _OBJECT_H_
#define _OBJECT_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"

//=============================
// マクロ定義
//=============================
#define MAX_OBJECT		(1024)	// オブジェクト最大数
#define MAX_PRIORITY	(PRIORITY_MAX)		// 優先順位最大数

//=============================
// オブジェクトクラス
//=============================
class CObject 
{
public:
	// オブジェクトの種類
	typedef enum
	{
		TYPE_NONE = 0,	// 初期化
		TYPE_SHADOW,	// 影
		TYPE_FIELD,		// 地面
		TYPE_CYLINDER,	// シリンダー
		TYPE_LEFTPLAYER,	// Lプレイヤー
		TYPE_RIGHTPLAYER,	// Rプレイヤー
		TYPE_BASEPLAYER,	// Bプレイヤー
		TYPE_PLAYERMANAGER,	// プレイヤー情報
		TYPE_TRIANGLE,		// 三角形
		TYPE_EFFECT,		// エフェクト
		TYPE_PARTICLE,		// パーティクル
		TYPE_ITEM,			// アイテム
		TYPE_ITEMDELIVER,	// アイテム運搬
		TYPE_OBSCURATE,		// 障害物
		TYPE_DECORATION,	// 飾り付け
		TYPE_ENEMY,			// 敵
		TYPE_ATTACKCHANGER,	// 攻撃切り替え
		TYPE_INDUCTION,		// 誘導
		TYPE_TIMER,			// タイマー
		TYPE_SCORE,			// スコア
		TYPE_PAUSE,			// ポーズ
		TYPE_QUIT,			// APP終了
		TYPE_TITLEUI,		// タイトルUI
		TYPE_TUTORIALUI,	// チュートリアルUI
		TYPE_GAMEUI,		// ゲームUI
		TYPE_COUNTDOWN,		// カウントダウン
		TYPE_MAX
	}TYPE;

	// 優先順位
	typedef enum
	{
		PRIORITY_SCENE = 0,		// シーンクラス
		PRIORITY_MESH,			// メッシュ
		PRIORITY_EVENTS,		// イベント[item / obsculate]
		PRIORITY_CHARACTOR,		// キャラクター
		PRIORITY_VISUALEFEFCT,	// 視覚効果
		PRIORITY_SHADOW,		// 影
		PRIORITY_CYLINDER,		// シリンダー
		PRIORITY_UI,			// UI
		PRIORITY_TRIANGLE,		// 三角形
		PRIORITY_COUNTDOWN,		// countdown
		PRIORITY_PAUSE,			// PAUSE
		PRIORITY_MAX
	}PRIORITY;

	CObject(PRIORITY priority = PRIORITY_EVENTS);
	virtual ~CObject();
	virtual HRESULT Init(void) = 0;
	virtual void Uninit(void) = 0;
	virtual void Update(void) = 0;
	virtual void Draw(void) = 0;
	static void ReleaseAll(void);
	static void UpdateAll(void);
	static void DrawAll(void);
	static int GetNumAll(void) { return m_nNumAll; }
	virtual void SetPosition(D3DXVECTOR3 pos) = 0;
	void Release(void);
	void SetType(TYPE type) { m_type = type; }
	TYPE GetType(void) { return m_type; }
	static CObject* GetTop(int nIdx) { return m_apTop[nIdx]; }
	CObject* GetNext(void) { return m_pNext; }

private:
	static CObject* m_apTop[MAX_PRIORITY];	// 先頭オブジェクトへのポインタ
	static CObject* m_apCur[MAX_PRIORITY];	// 最後尾オブジェクトへのポインタ
	CObject* m_pPrev;		// 前のオブジェクトへのポインタ
	CObject* m_pNext;		//  次のオブジェクトへのポインタ
	bool m_bDeath;			// 死亡フラグ

	static int m_nNumAll;	// 総数を格納
	int m_nPriority;	// 自身の優先順位を格納
	TYPE m_type;		// オブジェクトの種類を格納
};

#endif