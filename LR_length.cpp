//==========================================
// 
// LR間の距離表示処理[LR_length.h]
// Author : Kajino Hiyori _Create2026/05/18~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "LR_length.h"
#include "baseplayer.h"
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "number2D.h"
#include "scene.h"
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "credit.h"

//=============================
// マクロ定義
//=============================
//=============================
// コンストラクタ
//=============================
CLRLength::CLRLength(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	memset(&m_apNumber[0], NULL, sizeof m_apNumber);	// ポインタのクリア
	memset(&m_aTecU[0], 0, sizeof m_aTecU);	// LR間の距離表示のUV座標を管理
}

//=============================
// デストラクタ
//=============================
CLRLength::~CLRLength()
{

}

//=============================
// LR間の距離表示生成処理
//=============================
CLRLength* CLRLength::Create(D3DXVECTOR3 pos, float fLength)
{
	CLRLength* pLRLength = NULL;

	if (pLRLength == NULL)
	{
		pLRLength = new CLRLength;
		if (pLRLength != NULL)
		{ // インスタンス生成に成功
			// 弾の初期化処理
			pLRLength->Init(pos, fLength);

			return pLRLength;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CLRLength::Init(D3DXVECTOR3 pos, float fLength)
{
	// 表示桁を管理
	SetTexU(fLength);

	for (int nCntLRLength = 0; nCntLRLength < LENGTH_DIGIT; nCntLRLength++)
	{
		// 数字の用意
		if (m_apNumber[nCntLRLength] == NULL)
		{ // 初期化が行われている場合
			m_apNumber[nCntLRLength] = CNumber2D::Create(D3DXVECTOR3(pos.x + nCntLRLength * NUMBER_WIDTH, pos.y, pos.z), 0);
		}
		else
		{ // 初期化に失敗
			return E_FAIL;
		}
		// オブジェクトにタイプを指定
		SetType(TYPE_TIMER);
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CLRLength::Uninit(void)
{
	for (int nCntLRLength = 0; nCntLRLength < LENGTH_DIGIT; nCntLRLength++)
	{
		// number2Dの終了処理
		if (m_apNumber[nCntLRLength] != NULL)
		{ // 使用されている場合
			m_apNumber[nCntLRLength]->Uninit();
			delete m_apNumber[nCntLRLength];
			m_apNumber[nCntLRLength] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CLRLength::Update(void)
{
	// シーン情報取得
	CScene::MODE mode = CManager::GetMode();
	

	switch (mode)
	{
	case CScene::MODE_TITLE:	// タイトル
		break;

	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		
		break;

	case CScene::MODE_RANKING:	// ランキング
		break;

	case CScene::MODE_CREDIT:	// クレジット
		break;
	}
}

//=============================
// 描画処理
//=============================
void CLRLength::Draw(void)
{
	return;
	for (int nCntLRLength = 0; nCntLRLength < LENGTH_DIGIT; nCntLRLength++)
	{
		// number2Dの描画処理
		m_apNumber[nCntLRLength]->Draw();
	}
}

//=============================
// 表示桁を管理
//=============================
void CLRLength::SetTexU(float fLength)
{
	for (int nCntLRLength = 0; nCntLRLength < LENGTH_DIGIT; nCntLRLength++)
	{
		if (nCntLRLength == LENGTH_DIGIT - 1)
		{
			m_aTecU[nCntLRLength] = (int)fLength % 10 / 1;
		}
		else
		{
			float fNumX = powf(static_cast <float>(10), static_cast <float>(LENGTH_DIGIT - nCntLRLength));		// 剰余算
			float fNumY = powf(static_cast <float>(10), static_cast <float>(LENGTH_DIGIT - nCntLRLength - 1));	// 除算
			m_aTecU[nCntLRLength] = (int)fLength % static_cast<int>(fNumX) / static_cast<int>(fNumY);
		}
	}
}

//=============================
// チュートリアル処理
//=============================
void CLRLength::UpdateTutorial(void)
{
	// Bplayerの情報取得
	CBasePlayer* pBasePlayer = static_cast<CTutorial*>(CManager::GetScene())->GetBasePlayer();

	if (pBasePlayer == NULL)
	{
		return;
	}
	float fLength = pBasePlayer->GetLRDistance();	// LR間の距離

	// 表示桁の管理
	SetTexU(fLength);

	// 1ポリゴンずつに表示する数字の桁を更新
	for (int nLRLength = 0; nLRLength < LENGTH_DIGIT; nLRLength++)
	{
		m_apNumber[nLRLength]->SetNum(m_aTecU[nLRLength]);
		m_apNumber[nLRLength]->SetColor(pBasePlayer->GetEnableMove());
	}
}

//=============================
// ゲーム処理
//=============================
void CLRLength::UpdateGame(void)
{
	// Bplayerの情報取得
	CBasePlayer* pBasePlayer = static_cast<CGame*>(CManager::GetScene())->GetBasePlayer();

	if (pBasePlayer == NULL)
	{
		return;
	}
	float fLength = pBasePlayer->GetLRDistance();	// LR間の距離

	// 表示桁の管理
	SetTexU(fLength);

	// 1ポリゴンずつに表示する数字の桁を更新
	for (int nLRLength = 0; nLRLength < LENGTH_DIGIT; nLRLength++)
	{
		m_apNumber[nLRLength]->SetNum(m_aTecU[nLRLength]);
		m_apNumber[nLRLength]->SetColor(pBasePlayer->GetEnableMove());
	}
}
