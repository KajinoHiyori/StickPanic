//==========================================
// 
// プレイヤー間のポリゴン処理[triangle.h]
// Author : Kajino Hiyori _Create2026/06/09
// 
//==========================================
#ifndef _TRIANGLE_H_
#define _TRIANGLE_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "game.h"
#include "player_protocol.h"
#include "triangleframe.h"

//=============================
// 前方宣言
//=============================
class CEnemy;	// 敵クラス
class CLeftPlayer;	// Lplayer
class CRightPlayer;	// Rplayer

//=============================
// トライアングルクラス
//=============================
class CTriangle : public CObject
{
public:
	// 攻撃の設定情報
	typedef enum
	{
		INFO_NONE = -1,	// 非攻撃状態
		INFO_GREEN,		// 緑攻撃
		INFO_VIOLET,	// 紫攻撃
		INFO_MAX
	}INFO;

	// 攻撃の種類
	typedef enum
	{
		TYPE_N_N = 0,	// 双方が攻撃状態でない
		TYPE_G_N,		// GREEN_NONE
		TYPE_G_V,		// GREEN_VIOLET
		TYPE_G_G,		// GREEN_GREEN
		TYPE_V_N,		// VIOLET_NONE
		TYPE_V_V,		// VIOLET_VIOLET
		TYPE_MAX
	}TYPE;

	CTriangle(CObject::PRIORITY priority = CObject::PRIORITY_TRIANGLE);
	~CTriangle();
	static CTriangle* Create(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetCollision(int nIdx, INFO info, int nCounter = 0);
	D3DXVECTOR3 GetCentroid(void) { return m_posCentroid; }
	D3DXVECTOR3 GetVertical(void) { return m_posVertical; }
	float GetArea(void) { return m_fArea; }
	TYPE GetType(void) { return m_type; }
	bool GetEnemyCollision(void) { return m_bCollision; }
	void Release(void) { CObject::Release(); m_pFrame->Release(); }

private:
	void SetLevel(void);
	bool CollisionOther(void);
	void CollisionEnemy(CEnemy* pEnemy, CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer);
	bool CrossCollision(D3DXVECTOR3 pos);
	float CollisionSurface(D3DXVECTOR3 pos);
	void UpdateTutorial(void);
	void UpdateGame(void);
	void SetVtx(void);
	void SetColor(void);
	void SetArea(void);
	void ResetType(CLeftPlayer* pLaftPlayer, CRightPlayer* pRightPlayer);
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;		// 頂点バッファ
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	D3DXVECTOR3 m_pos;			// 位置
	D3DXVECTOR3 m_rot;			// 向き
	D3DXVECTOR3 m_posLeft;		// Lプレイヤーの位置
	D3DXVECTOR3 m_posRight;		// Rプレイヤーの位置
	D3DXVECTOR3 m_posBase;		// ベースプレイヤーの位置
	D3DXVECTOR3 m_posCentroid;	// 三角形の重心
	D3DXVECTOR3 m_posVertical;	// 三角形の垂線[LRの中点]
	D3DXCOLOR m_colLeft;		// Lプレイヤーの色
	D3DXCOLOR m_colRight;		// Rプレイヤーの色
	D3DXCOLOR m_colBase;		// ベースプレイヤーの色
	int m_nIdxTexture;		// テクスチャのインデックスを格納
	bool m_bCrossProduct;	// 外積判定の切り替え[true : 0.0fを越えると衝突判定 / false : 0.0f未満で衝突判定]
	INFO m_aInfo[NUM_PLAYABLEPLAYER];			// 設定情報[NUM_PLAYABLEPLAYER]
	TYPE m_type;								// 攻撃の種類
	TYPE m_typeOld;								// 過去の攻撃状態
	int m_aAttackCounter[NUM_PLAYABLEPLAYER];	// 攻撃までの時間
	float m_fArea;	// 三角形の面積
	float m_fAlpha;	// 三角形の透明度
	int m_nAttackMul;	// 攻撃力乗算値
	bool m_bCollision;	// 三角形内に有効攻撃の敵がいるかを管理
	CTriangleFrame* m_pFrame;	// 縁クラス
};


#endif // !_TRIANGLE_H_