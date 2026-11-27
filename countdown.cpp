//========================================================
// 
// カウントダウン処理[countdown.cpp]
// Author : Kajino Hiyori _Create2026/08/03
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "countdown.h"
#include "polygon2D.h"
#include "manager.h"
#include "scene.h"
#include "game.h"
#include "texture.h"
#include "fade.h"
#include "input.h"
#include "timer.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define UFO_POS				(D3DXVECTOR3(640.0f, 185.0f, 0.0f))	// UFOの位置
#define UFO_RATE			(0.8f)	// UFOの拡大率
#define UFO_WIDTH			(106.5f * UFO_RATE)	// UFOの幅
#define UFO_HEIGHT			(70.5f * UFO_RATE * 2.0f)	// UFOの高さ
#define SPOT_POS			(D3DXVECTOR3(640.0f, UFO_POS.y -20.0f, 0.0f))	// SPOTの位置
#define SPOT_RATE			(3.1f)	// SPOTの拡大率
#define SPOT_WIDTH			(36.0f * SPOT_RATE)	// SPOTの幅
#define SPOT_HEIGHT			(144.0f * SPOT_RATE)	// SPOTの高さ
#define COUNTDOWN_POS		(D3DXVECTOR3(SPOT_POS.x, SPOT_POS.y + 350.0f, 0.0f))	// 数字の位置
#define COUNTDOWN_RATE		(1.5f)	// 数字の拡大率
#define NUM_WIDTH			(50.0f * COUNTDOWN_RATE)	// 数字の幅
#define NUM_HEIGHT			(50.0f * COUNTDOWN_RATE)	// 数字の高度
#define DIS_NUMTOP			(3.6f)	// 上端の減少幅
#define DIS_NUMBUTTON		(3.0f)	// 下端の減少幅
#define GO_WIDTH			(150.0f * COUNTDOWN_RATE)	// goの幅
#define GO_HEIGHT			(50.0f * COUNTDOWN_RATE)	// goの高さ
#define MOVE_Y				(10.0f)	// 浮上速度
#define MOVE_X				(25.0f)	// UFOのはける速度
#define COUNTDOWN_INTERVAL	(90)	// カウントダウン間隔
#define STOP_TIME			(60)	// 停止時間
#define RESET_LIGHT			(20)	// ライト収縮間隔
#define RESET_UFO			(30)	// UFO移動時間

//=============================
// 静的メンバ変数宣言
//=============================
const char* CCountDown::m_apFileName[CCountDown::TYPE_MAX]
{
	"data\\TEXTURE\\countdown\\countdown_000.png",	// スポットライト[1]
	"data\\TEXTURE\\countdown\\countdown_001.png",	// UFO[0]
	"data\\TEXTURE\\countdown\\countdown_002.png",	// 3[2]
	"data\\TEXTURE\\countdown\\countdown_003.png",	// 2[3]
	"data\\TEXTURE\\countdown\\countdown_004.png",	// 1[4]
	"data\\TEXTURE\\countdown\\countdown_005.png",	// GO!!![5]
};

//=============================
// コンストラクタ
//=============================
CCountDown::CCountDown(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_nCountdownCounter = 0;	// カウントダウンカウンター
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
	m_phase = PHASE_NONE;	// フェーズ情報
	m_bDisp = true;
}

//=============================
// デストラクタ
//=============================
CCountDown::~CCountDown()
{

}

//=============================
// 生成処理
//=============================
CCountDown* CCountDown::Create(void)
{
	CCountDown* pCountDown = NULL;
	if (pCountDown == NULL)
	{
		pCountDown = new CCountDown;
		if (pCountDown != NULL)
		{ // 生成に成功
			// 初期化処理
			pCountDown->Init();
			pCountDown->SetType(CObject::TYPE_COUNTDOWN);
			return pCountDown;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CCountDown::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_UFO] = CPolygon2D::Create(UFO_POS, UFO_WIDTH, UFO_HEIGHT, COLOR_WHITE, CPolygon2D::CENTER_BUTTON);
	m_apPolygon[TYPE_SPOTLIGHT] = CPolygon2D::Create(SPOT_POS, SPOT_WIDTH, SPOT_HEIGHT, COLOR_WHITE, CPolygon2D::CENTER_TOP);
	m_apPolygon[TYPE_THREE] = CPolygon2D::Create(COUNTDOWN_POS, 0.0f, NUM_HEIGHT, COLOR_WHITE, CPolygon2D::UPRIGHT, 0.0f);
	m_apPolygon[TYPE_TWO] = CPolygon2D::Create(COUNTDOWN_POS, 0.0f, NUM_HEIGHT, COLOR_WHITE, CPolygon2D::UPRIGHT, 0.0f);
	m_apPolygon[TYPE_ONE] = CPolygon2D::Create(COUNTDOWN_POS, 0.0f, NUM_HEIGHT, COLOR_WHITE, CPolygon2D::UPRIGHT, 0.0f);
	m_apPolygon[TYPE_GO] = CPolygon2D::Create(COUNTDOWN_POS, 0.0f, GO_HEIGHT, COLOR_WHITE, CPolygon2D::UPRIGHT, 0.0f);

	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{
			int nIdx = CManager::GetTexture()->Register(m_apFileName[nCntType]);
			m_apPolygon[nCntType]->SetTextureIdx(nIdx);
		}
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CCountDown::Uninit(void)
{
	// ポリゴンの破棄
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		// ポリゴンの終了処理
		if (m_apPolygon[nCntType] != NULL)
		{
			m_apPolygon[nCntType]->Uninit();
		}
		m_apPolygon[nCntType] = NULL;
	}
}

//=============================
// 更新処理
//=============================
void CCountDown::Update(void)
{
	if (m_bDisp == false)
	{ // 非表示状態で早期リターン
		return;
	}

	switch (CManager::GetMode())
	{
	case CScene::MODE_GAME:	// ゲーム中
		UpdateGame();
		break;

	default:	// ERROR
		return;
		break;
	}
}

//=============================
// 描画処理
//=============================
void CCountDown::Draw(void)
{
	if (m_bDisp == false)
	{ // 非表示状態で早期リターン
		return;
	}

	// ポリゴンの描画
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		// ポリゴンの描画処理
		if (m_apPolygon[nCntType] != NULL)
		{
			m_apPolygon[nCntType]->Draw();
		}
	}
}

//=============================
// ゲーム中の更新処理
//=============================
void CCountDown::UpdateGame(void)
{
	// フェーズに合わせて処理を変更
	switch (m_phase)
	{
	case PHASE_NONE:
		// PHASE_NONEの更新処理
		UpdatePhaseNone();
		break;

	case PHASE_THREE:
		// PHASE_THREEの更新処理
		UpdatePhase3();
		break;

	case PHASE_TWO:
		// PHASE_TWOの更新処理
		UpdatePhase2();
		break;

	case PHASE_ONE:
		// PHASE_ONEの更新処理
		UpdatePhase1();
		break;

	case PHASE_GO:
		// PHASE_GOの更新処理
		UpdatePhaseGo();
		break;

	case PHASE_LIGHT:
		// PHASE_LIGHTの更新処理
		UpdatePhaseLight();
		break;

	case PHASE_UFORETURN:
		// PHASE_UFORETURNの更新処理
		UpdatePhaseUfo();
		break;

	default:
		break;
	}
}

//=============================
// PHASE_NONEの更新処理
//=============================
void CCountDown::UpdatePhaseNone(void)
{
	if (CManager::GetFadeState() == CFade::STATE_FADENONE)
	{ // フェード終了
		// 次のフェーズに移行
		m_phase = PHASE_THREE;
		m_apPolygon[TYPE_THREE]->SetWidthTop(NUM_WIDTH);	// 上端の幅
		m_apPolygon[TYPE_THREE]->SetWidthButton(NUM_WIDTH);	// 下端の幅
		CManager::GetSound()->Play(CSound::SE_CDNORMAL);
	}
}

//=============================
// PHASE_THREEの更新処理
//=============================
void CCountDown::UpdatePhase3(void)
{
	m_nCountdownCounter++;	// カウンターの加算

	// 情報取得
	float fTop = m_apPolygon[TYPE_THREE]->GetWidthTop();	// 上端の幅
	float fButton = m_apPolygon[TYPE_THREE]->GetWidthButton();	// 下端の幅
	D3DXVECTOR3 pos = m_apPolygon[TYPE_THREE]->GetPosition();	// 位置
	
	// 情報更新
	if (m_nCountdownCounter >= STOP_TIME)
	{
		fTop -= DIS_NUMTOP * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		fButton -= DIS_NUMBUTTON * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		pos.y -= MOVE_Y;
		if (fTop <= 0.0f || fButton <= 0.0f)
		{
			fTop = 0.0f;
			fButton = 0.0f;
		}
	}
	// 情報更新
	m_apPolygon[TYPE_THREE]->SetWidthTop(fTop);	// 上端の幅
	m_apPolygon[TYPE_THREE]->SetWidthButton(fButton);	// 下端の幅
	m_apPolygon[TYPE_THREE]->SetPosition(pos);	// 位置
	
	// 一定時間経過で次のフェーズへ
	if (m_nCountdownCounter > COUNTDOWN_INTERVAL)
	{
		// TYPE_THREEの更新
		m_apPolygon[TYPE_THREE]->SetWidthTop(0.0f);	// 上端の幅
		m_apPolygon[TYPE_THREE]->SetWidthButton(0.0f);	// 下端の幅
	
		// TYPE_TWOの更新
		m_apPolygon[TYPE_TWO]->SetWidthTop(NUM_WIDTH);	// 上端の幅
		m_apPolygon[TYPE_TWO]->SetWidthButton(NUM_WIDTH);	// 下端の幅

		m_nCountdownCounter = 0;	// カウンターのクリア

		// 次のフェーズに移行
		m_phase = PHASE_TWO;
		CManager::GetSound()->Play(CSound::SE_CDNORMAL);
	}
}

//=============================
// PHASE_TWOの更新処理
//=============================
void CCountDown::UpdatePhase2(void)
{
	m_nCountdownCounter++;	// カウンターの加算

	// 情報取得
	float fTop = m_apPolygon[TYPE_TWO]->GetWidthTop();	// 上端の幅
	float fButton = m_apPolygon[TYPE_TWO]->GetWidthButton();	// 下端の幅
	D3DXVECTOR3 pos = m_apPolygon[TYPE_TWO]->GetPosition();	// 位置

	// 情報更新
	if (m_nCountdownCounter >= STOP_TIME)
	{
		fTop -= DIS_NUMTOP * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		fButton -= DIS_NUMBUTTON * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		pos.y -= MOVE_Y;
		if (fTop <= 0.0f || fButton <= 0.0f)
		{
			fTop = 0.0f;
			fButton = 0.0f;
		}
	}
	// 情報更新
	m_apPolygon[TYPE_TWO]->SetWidthTop(fTop);	// 上端の幅
	m_apPolygon[TYPE_TWO]->SetWidthButton(fButton);	// 下端の幅
	m_apPolygon[TYPE_TWO]->SetPosition(pos);	// 位置

	// 一定時間経過で次のフェーズへ
	if (m_nCountdownCounter > COUNTDOWN_INTERVAL)
	{
		// TYPE_TWOの更新
		m_apPolygon[TYPE_TWO]->SetWidthTop(0.0f);	// 上端の幅
		m_apPolygon[TYPE_TWO]->SetWidthButton(0.0f);	// 下端の幅

		// TYPE_ONEの更新
		m_apPolygon[TYPE_ONE]->SetWidthTop(NUM_WIDTH);	// 上端の幅
		m_apPolygon[TYPE_ONE]->SetWidthButton(NUM_WIDTH);	// 下端の幅

		m_nCountdownCounter = 0;	// カウンターのクリア
		// 次のフェーズに移行
		m_phase = PHASE_ONE;
		CManager::GetSound()->Play(CSound::SE_CDNORMAL);
	}
}

//=============================
// PHASE_ONEの更新処理
//=============================
void CCountDown::UpdatePhase1(void)
{
	m_nCountdownCounter++;	// カウンターの加算

	// 情報取得
	float fTop = m_apPolygon[TYPE_ONE]->GetWidthTop();	// 上端の幅
	float fButton = m_apPolygon[TYPE_ONE]->GetWidthButton();	// 下端の幅
	D3DXVECTOR3 pos = m_apPolygon[TYPE_ONE]->GetPosition();	// 位置

	// 情報更新
	if (m_nCountdownCounter >= STOP_TIME)
	{
		fTop -= DIS_NUMTOP * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		fButton -= DIS_NUMBUTTON * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL);
		pos.y -= MOVE_Y;
		if (fTop <= 0.0f || fButton <= 0.0f)
		{
			fTop = 0.0f;
			fButton = 0.0f;
		}
	}
	// 情報更新
	m_apPolygon[TYPE_ONE]->SetWidthTop(fTop);	// 上端の幅
	m_apPolygon[TYPE_ONE]->SetWidthButton(fButton);	// 下端の幅
	m_apPolygon[TYPE_ONE]->SetPosition(pos);	// 位置

	// 一定時間経過で次のフェーズへ
	if (m_nCountdownCounter > COUNTDOWN_INTERVAL)
	{
		// TYPE_ONEの更新
		m_apPolygon[TYPE_ONE]->SetWidthTop(0.0f);	// 上端の幅
		m_apPolygon[TYPE_ONE]->SetWidthButton(0.0f);	// 下端の幅

		// TYPE_GOの更新
		m_apPolygon[TYPE_GO]->SetWidthTop(GO_WIDTH);	// 上端の幅
		m_apPolygon[TYPE_GO]->SetWidthButton(GO_WIDTH);	// 下端の幅

		m_nCountdownCounter = 0;	// カウンターのクリア
		// 次のフェーズに移行
		m_phase = PHASE_GO;
		CManager::GetSound()->Play(CSound::SE_CDGO);
	}
}

//=============================
// PHASE_GOの更新処理
//=============================
void CCountDown::UpdatePhaseGo(void)
{
	m_nCountdownCounter++;	// カウンターの加算

	// 情報取得
	float fTop = m_apPolygon[TYPE_GO]->GetWidthTop();	// 上端の幅
	float fButton = m_apPolygon[TYPE_GO]->GetWidthButton();	// 下端の幅
	D3DXVECTOR3 pos = m_apPolygon[TYPE_GO]->GetPosition();	// 位置

	// 情報更新
	if (m_nCountdownCounter >= STOP_TIME)
	{
		fTop -= DIS_NUMTOP * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL) * 3.0f;
		fButton -= DIS_NUMBUTTON * ((float)m_nCountdownCounter / (float)COUNTDOWN_INTERVAL) * 3.0f;
		pos.y -= MOVE_Y;
		if (fTop <= 0.0f || fButton <= 0.0f)
		{
			fTop = 0.0f;
			fButton = 0.0f;
		}
	}
	// 情報更新
	m_apPolygon[TYPE_GO]->SetWidthTop(fTop);	// 上端の幅
	m_apPolygon[TYPE_GO]->SetWidthButton(fButton);	// 下端の幅
	m_apPolygon[TYPE_GO]->SetPosition(pos);	// 位置

	// 一定時間経過で次のフェーズへ
	if (m_nCountdownCounter > COUNTDOWN_INTERVAL)
	{
		// TYPE_GOの更新
		m_apPolygon[TYPE_GO]->SetWidthTop(0.0f);	// 上端の幅
		m_apPolygon[TYPE_GO]->SetWidthButton(0.0f);	// 下端の幅

		m_nCountdownCounter = 0;	// カウンターのクリア
		// 次のフェーズに移行
		m_phase = PHASE_LIGHT;
		CManager::GetSound()->Play(CSound::SE_CDLIGHT);
	}
}

//=============================
// PHASE_LIGHTの更新処理
//=============================
void CCountDown::UpdatePhaseLight(void)
{
	m_nCountdownCounter++;	// カウンターの加算

	// 情報取得
	float fHeight = m_apPolygon[TYPE_SPOTLIGHT]->GetHeight();	// 高さ
	float fRate = (float)m_nCountdownCounter / (float)RESET_LIGHT; // 割合

	// 情報更新
	fHeight = SPOT_HEIGHT * (1.0f - fRate);

	// 情報更新
	m_apPolygon[TYPE_SPOTLIGHT]->SetHeight(fHeight);	// 高さ
	m_apPolygon[TYPE_SPOTLIGHT]->SetTexMaxHeight(1.0f - fRate);	// 下端の幅

	if (m_nCountdownCounter > RESET_LIGHT)
	{
		m_apPolygon[TYPE_SPOTLIGHT]->SetHeight(0.0f);	// 高さ
		m_apPolygon[TYPE_SPOTLIGHT]->SetTexMaxHeight(1.0f);	// 下端の幅

		m_nCountdownCounter = 0;	// カウンターのクリア
		// 次のフェーズに移行
		m_phase = PHASE_UFORETURN;
		CManager::GetSound()->Play(CSound::SE_CDUFO_MOVE);
	}
}

//=============================
// PHASE_UFORETURNの更新処理
//=============================
void CCountDown::UpdatePhaseUfo(void)
{
	m_nCountdownCounter++;	// カウンターの加算
	
	// 情報取得
	D3DXVECTOR3 pos = m_apPolygon[TYPE_UFO]->GetPosition();	// 位置

	// 位置更新
	pos.x -= MOVE_X;
	m_apPolygon[TYPE_UFO]->SetPosition(pos);	// 位置

	if (m_nCountdownCounter > RESET_UFO)
	{
		m_bDisp = false;
		// ゲーム開始
		static_cast<CGame*>(CManager::GetScene())->SetState(CGame::STATE_GAMING);
		static_cast<CGame*>(CManager::GetScene())->GetTimer()->SetOperate(true);
		// BGMの再生
		CManager::GetSound()->Play(CSound::BGM_GAME);
	}
}
