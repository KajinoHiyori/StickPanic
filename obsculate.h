//========================================================
// 
// 障害物処理[obsculate.h]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
#ifndef _OBSCURATE_H_
#define	_OBSCURATE_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CModel;	// モデルクラス

//=============================
// 障害物クラス
//=============================
class CObsculate : public CObjectX
{
public:
	// 障害物の種類
	typedef enum
	{
		TYPE_NONE = -1,	// 初期化[-1]
		TYPE_FENCE,		// 柵[0]
		TYPE_DRUMCAN,	// ドラム缶[1]
		TYPE_MAX
	}TYPE;

	// 書き出し用構造体定義
	typedef struct
	{
		TYPE type;	// 種類
		D3DXVECTOR3 pos;	// 位置
		D3DXVECTOR3 rot;	// 向き
	}SAVE;

	static CObsculate* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	CObsculate(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CObsculate();
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, TYPE type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetJump(void);
	void Explosion(float fRadius);
	bool CollisionOther(D3DXVECTOR3 *pPos, D3DXVECTOR3 posOld, float fRadius, float fHeight);
	TYPE GetType(void) { return m_type; }
	static int GetNumAll(void) { return m_nNumAll; }
	static void Save(void);
	static void Load(void);

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	static const char* m_apFileName[TYPE_MAX];	// 共有モデル名
	static int m_nNumAll;	// 総数
	TYPE m_type;	// 種類
	D3DXVECTOR3 m_move;	// 移動量
	float m_fWidth;		// 横幅
	float m_fDepth;		// 奥行き
	float m_fLength;	// 対角線の長さ
	float m_fAngle;	// 対角線の角度
	bool m_bJump;	// ジャンプ
};

#endif