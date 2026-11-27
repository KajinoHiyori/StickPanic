//========================================================
// 
// 三角形縁処理[triangleframe.h]
// Author : Kajino Hiyori _Create2026/08/04
//
//========================================================
#ifndef _TRIANGLE_FRAME_H_
#define _TRIANGLE_FRAME_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPolygon3D;		// オブジェクト3Dクラス
class CPolygonField;	// 地面と平行なポリゴンクラス

//=============================
// 三角形縁クラス
//=============================
class CTriangleFrame : public CObject
{
public:
	// 辺の種類
	typedef enum
	{
		TYPE_LR = 0,	// LR間
		TYPE_LB,		// LB間
		TYPE_RB,		// RB間
		TYPE_MAX
	}TYPE;

	// 縁演出の種類
	typedef enum
	{
		EDGESTATE_NONE = 0,	// 演出なし
		EDGESTATE_FRASH,	// 点滅
		EDGESTATE_MAX
	}EDGESTATE;

	// 壁演出の種類
	typedef enum
	{
		WALLSTATE_NONE = 0,	// 演出なし
		WALLSTATE_UP,		// 上昇演出
		WALLSTATE_DOWN,		// 下降演出
		WALLSTATE_MAX
	}WALLSTATE;

	CTriangleFrame(CObject::PRIORITY priority = CObject::PRIORITY_TRIANGLE);
	~CTriangleFrame();
	static CTriangleFrame* Create(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetEdgeEffect(D3DXCOLOR col) {m_edgeState = EDGESTATE_FRASH; m_edgecol = col; SetVtxEdgeCol(); }
	void SetWallEffect(D3DXCOLOR col, WALLSTATE wallState, float fDest);
	WALLSTATE GetWallState(void) { return m_wallState; }

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateEdgeState(void);
	void UpdateWallState(void);
	void SetVtxEdge(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	void SetVtxEdgeCol(void);
	void SetVtxWall(D3DXVECTOR3 posLeft, D3DXVECTOR3 posRight, D3DXVECTOR3 posBase);
	void SetVtxWallCol(void);
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuffEdge;	// 頂点バッファのへのポインタ
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuffWall;	// 頂点バッファのへのポインタ
	EDGESTATE m_edgeState;		// 縁の状態管理
	D3DXCOLOR m_edgecol;		// 縁の色
	int m_nEdgeCounter;			// 縁カウンター
	bool m_bEdgeChanger;		// 縁の状態管理[true : 黒 / false : 指定色]
	WALLSTATE m_wallState;		// 演出の状態管理
	D3DXCOLOR m_wallcol;		// 演出の色
	float m_fWallHeight;		// 高度管理
	float m_fWallHeightDest;	// 高度管理
	int m_nWallCounter;			// 演出カウンター
	int m_nTextureIdx;			// テクスチャインデックス
};
#endif // !_GAME_UI_H_