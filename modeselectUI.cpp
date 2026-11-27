//========================================================
// 
// モード選択UI処理[modeselectUI.cpp]
// Author : Kajino Hiyori _Create2026/09/03
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "tutorial.h"
#include "modeselectUI.h"
#include "texture.h"
#include "polygonField.h"
#include "manager.h"
#include "renderer.h"
#include "sound.h"
#include "debugproc.h"
#include "leftplayer.h"
#include "rightplayer.h"
#include "baseplayer.h"
#include "fade.h"
#include "input.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define ALL_RATE			(2.5f)		// 全体の拡大率
#define ROT					(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 向き管理
#define BG_WIDTH			(580.0f * ALL_RATE)	// 背景の幅
#define BG_DEPTH			(420.0f * 0.5f * ALL_RATE)		// 背景の奥行
#define FRAME_WIDTH			(640.0f * ALL_RATE * 0.5f)	// 枠の幅
#define FRAME_DEPTH			(480.0f * ALL_RATE * 0.5f)	// 枠の奥行
#define NORMALIZE_BG_X		(-FRAME_WIDTH + 30.0f * ALL_RATE)	// 背景の正規化 
#define FLICKER				(0.5f)	// ちらつき軽減
#define NORMALIZE_ICON_X	(ICON_WIDTH * 2)	// アイコンの位置X正規化
#define NORMALIZE_ICON_Y	(100.0f)	// アイコンの高度正規化
#define NORMALIZE_ICON_Z	(100.0f)	// アイコンの位置X正規化
#define ICON_RATE			(0.8f)		// アイコン拡大率
#define ICON_WIDTH			(256.0f * ICON_RATE)	// アイコン幅
#define ICON_DEPTH			(160.0f * ICON_RATE)	// アイコン奥行
#define NEXT_MODE			(150)	// 次のモードに遷移するまでの間隔

//=============================
// 静的メンバ変数宣言
//=============================
const char* CModeSelectUI::m_apFileName[TEXTURE_MAX] =	// 吹き出しのテクスチャ
{
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect000.png",
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect001.png",
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect002.png",
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect003.png",
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect004.png",
	"data\\TEXTURE\\tutorialUI\\modeselect\\modeselect005.png",
};

//=============================
// コンストラクタ
//=============================
CModeSelectUI::CModeSelectUI(CObject::PRIORITY priority) : CObject(priority)
{
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		m_apPolygon[nPolygon] = NULL;	// ポリゴン情報
		m_abDisp[nPolygon] = true;	// 表示管理
	}
	m_Pos = INIT_D3DVEC3;		// 位置情報
	m_Rot = (D3DXVECTOR3(0.0f, 0.0f, 0.0f));		// 向き情報
	m_nCounter = 0;	// 選択管理カウンター
	m_type = TYPE_NONE;
	m_bCollisionOld = false;
}

//=============================
// デストラクタ
//=============================
CModeSelectUI::~CModeSelectUI()
{

}

//=============================
// 生成処理
//=============================
CModeSelectUI* CModeSelectUI::Create(TYPE type, D3DXVECTOR3 pos)
{
	CModeSelectUI* pModeSelectUI = NULL;
	if (pModeSelectUI == NULL)
	{ // NULLが設定できている場合
		pModeSelectUI = new CModeSelectUI;
		if (pModeSelectUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pModeSelectUI->Init(type, pos);

			// 種類設定
			pModeSelectUI->SetType(TYPE_TUTORIALUI);

			return pModeSelectUI;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CModeSelectUI::Init(TYPE type, D3DXVECTOR3 pos)
{
	// 自身の種類を設定
	m_type = type;
	m_Pos = pos;

	// テクスチャ情報取得
	CTexture* pTexture = CManager::GetTexture();

	// ポリゴンの用意
	m_apPolygon[TEXTYPE_FRAME] = CPolygonField::Create(D3DXVECTOR3(0.0f, 0.0f + FLICKER, 0.0f), ROT, COLOR_WHITE, FRAME_WIDTH, FRAME_DEPTH);
	switch (type)
	{
	case TYPE_GAME:	// ゲーム
		m_apPolygon[TEXTYPE_BG] = CPolygonField::Create(D3DXVECTOR3(NORMALIZE_BG_X, 0.0f, 0.0f), ROT, COLOR_CYAN, 0.0f, BG_DEPTH, CPolygonField::LEFT_MIDDLE);
		m_apPolygon[TEXTYPE_FRAME]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_GAME_FRAME]));
		break;

	case TYPE_TITLE:	// タイトル
		m_apPolygon[TEXTYPE_BG] = CPolygonField::Create(D3DXVECTOR3(NORMALIZE_BG_X, 0.0f, 0.0f), ROT, COLOR_ORANGE, 0.0f, BG_DEPTH, CPolygonField::LEFT_MIDDLE);
		m_apPolygon[TEXTYPE_FRAME]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_TITLE_FRAME]));
		break;
	}
	m_apPolygon[TEXTYPE_ICON_L] = CPolygonField::Create(D3DXVECTOR3(-NORMALIZE_ICON_X, FLICKER * 2.0f, NORMALIZE_ICON_Z), ROT, COLOR_WHITE, ICON_WIDTH, ICON_DEPTH);
	m_apPolygon[TEXTYPE_ICON_L]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_ICONL]));
	m_apPolygon[TEXTYPE_ICON_R] = CPolygonField::Create(D3DXVECTOR3(0.0f, FLICKER * 2.0f, NORMALIZE_ICON_Z), ROT, COLOR_WHITE, ICON_WIDTH, ICON_DEPTH);
	m_apPolygon[TEXTYPE_ICON_R]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_ICONR]));
	m_apPolygon[TEXTYPE_ICON_B] = CPolygonField::Create(D3DXVECTOR3(NORMALIZE_ICON_X, FLICKER * 2.0f, NORMALIZE_ICON_Z), ROT, COLOR_WHITE, ICON_WIDTH, ICON_DEPTH);
	m_apPolygon[TEXTYPE_ICON_B]->SetTextureIdx(pTexture->Register(m_apFileName[TEXTURE_ICONB]));

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CModeSelectUI::Uninit(void)
{
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		if (m_apPolygon[nPolygon] != NULL)
		{ // 吹き出しの破棄
			m_apPolygon[nPolygon]->Uninit();
			m_apPolygon[nPolygon] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CModeSelectUI::Update(void)
{
	bool bCollision = Collison(static_cast<CTutorial*>(CManager::GetScene())->GetLeftPlayer(),
		static_cast<CTutorial*>(CManager::GetScene())->GetRightPlayer(),
		static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer());

	// 当たり判定を管理
	if (bCollision == true)
	{
		if (m_bCollisionOld == false)
		{ // 効果音設定
			if (m_type == TYPE_GAME)
			{
				CManager::GetSound()->Play(CSound::SE_MODESELECT_GAME);
			}
			else
			{
				CManager::GetSound()->Play(CSound::SE_MODESELECT_TITLE);
			}
		}
		m_nCounter++;
		if (m_nCounter >= NEXT_MODE)
		{ // 最大値を超えないよう設定
			m_nCounter = NEXT_MODE;
			if (CManager::GetFadeState() == CFade::STATE_FADENONE && m_type == TYPE_GAME)
			{ // 次のモードへの遷移
				CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_GAME, CFade::STATE_FADEOUT);
				CManager::GetSound()->Play(CSound::SE_ENTER);
			}
			else if (CManager::GetFadeState() == CFade::STATE_FADENONE && m_type == TYPE_TITLE)
			{ // 次のモードへの遷移
				CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_BLACK, CScene::MODE_TITLE, CFade::STATE_FADEOUT);
				CManager::GetSound()->Play(CSound::SE_ENTER);
			}
		}
	}
	else if (CManager::GetFadeState() == CFade::STATE_FADENONE)
	{
		// 効果音設定
		if (m_type == TYPE_GAME)
		{
			CManager::GetSound()->Stop(CSound::SE_MODESELECT_GAME);
		}
		else
		{
			CManager::GetSound()->Stop(CSound::SE_MODESELECT_TITLE);
		}
		m_nCounter--;
		if (m_nCounter <= 0)
		{
			m_nCounter = 0;
		}
	}

	// 過去の判定を保存
	m_bCollisionOld = bCollision;

	// 背景更新処理
	UpdateBG();
}

//=============================
// 描画処理
//=============================
void CModeSelectUI::Draw(void)
{
	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();	// デバイスの取得
	
	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);	// アルファテストを有効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);	// 比較方法を設定(基準値より大きい場合描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)

	// ライトをオフにする
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
	
	D3DXMATRIX mtxTrans, mtxRot;	// 計算用マトリックス
	D3DXMATRIX mtxView;		// ビューマトリックスの取得
	D3DXMATRIX mtxSet;		//設定用マトリックスの格納

	// 親となるマトリックスを設定
	D3DXMatrixIdentity(&mtxSet);

	// ビューマトリックスを取得する
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_Rot.y, m_Rot.x, m_Rot.z);
	D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_Pos.x, m_Pos.y, m_Pos.z);
	D3DXMatrixMultiply(&mtxSet, &mtxSet, &mtxTrans);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxSet);

	// ポリゴンの描画
	for (int nPolygon = 0; nPolygon < TEXTYPE_MAX; nPolygon++)
	{
		if (m_apPolygon[nPolygon] == NULL || m_abDisp[nPolygon] == false)
		{
			continue;
		}	// 矢印の描画
		m_apPolygon[nPolygon]->Draw(mtxSet);
	}

	// ライトをオンにする
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);	// アルファテストを無効にする
	pDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);	// 比較方法を設定(条件に関わらず描画)
	pDevice->SetRenderState(D3DRS_ALPHAREF, 0);	// アルファテストの参照値を設定(この場合、0より大きい場合は描画)
}

//=============================
// 当たり判定
//=============================
bool CModeSelectUI::Collison(CLeftPlayer* pLeftPlayer, CRightPlayer* pRightPlayer, CBasePlayer* pBasePlayer)
{
	// 位置情報を格納
	D3DXVECTOR3 aPos[3];	// プレイヤーの分だけ配列を用意
	aPos[0] = pLeftPlayer->GetPosition();
	aPos[1] = pRightPlayer->GetPosition();
	aPos[2] = pBasePlayer->GetPosition();

	// アイコン表示管理
	for (int nPlayer = 0; nPlayer < 3; nPlayer++)
	{
		if (aPos[nPlayer].x >= m_Pos.x - FRAME_WIDTH && aPos[nPlayer].x <= m_Pos.x + FRAME_WIDTH		// X範囲判定
			&& aPos[nPlayer].z >= m_Pos.z - FRAME_DEPTH && aPos[nPlayer].z <= m_Pos.z + FRAME_DEPTH)	// Z範囲判定
		{
			m_abDisp[nPlayer + TEXTYPE_ICON_L] = true;
		}
		else
		{
			m_abDisp[nPlayer + TEXTYPE_ICON_L] = false;
		}
	}

	// 全体の判定
	bool bCollisionAll = true;

	// 全体の判定処理
	for (int nPlayer = 0; nPlayer < 3; nPlayer++)
	{
		if (m_abDisp[nPlayer + TEXTYPE_ICON_L] == false)
		{ // 非表示→エリア内にいない
			bCollisionAll = false;
		}
	}

	return bCollisionAll;
}

//=============================
// 背景更新処理
//=============================
void CModeSelectUI::UpdateBG(void)
{
	float fRate = (float)m_nCounter / NEXT_MODE;	// 進行具合を管理
	m_apPolygon[TEXTYPE_BG]->SetWidth(BG_WIDTH * fRate);	// 幅を変更
}