/*==============================================================================

   頂点管理 [polygon.cpp]
														 Author :
														 Date   :
--------------------------------------------------------------------------------

==============================================================================*/
#include "main.h"
#include "polygon.h"
#include "sprite.h"
#include "keyboard.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define NUM_VERTEX 36

#define		TexSizeX (1.0f / 3.0f)	//さいころの目１つの長さ
#define		TexSizeY (1.0f / 3.0f)

//*****************************************************************************
// プロトタイプ宣言
//*****************************************************************************



//*****************************************************************************
// グローバル変数
//*****************************************************************************

Object3D	BoxLeft;

Camera		CameraObject;


//頂点データを格納するバッファオブジェクト
static ID3D11Buffer* g_VertexBuffer = NULL;
//テクスチャ
static ID3D11ShaderResourceView* g_Texture = NULL;

//頂点のデータ
/*        v0             v1
          o---------------o
		  |               |
		  |               |
		  |      表       |
		  |               |
		  |               |
		  o---------------o
		  v2             v3         
*/
VERTEX_3D	Vertex[NUM_VERTEX] =
{
	//BOXの天井のポリゴン
	{//v0
		XMFLOAT3(-0.5f, 0.5f, 0.5f),		//座標
		XMFLOAT3(0.0f, 0.0f, 0.0f),			//法線
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),	//カラー
		XMFLOAT2(TexSizeX * 0,TexSizeY * 0)	//テクスチャ座標
	},
	{//v1
		XMFLOAT3(0.5f, 0.5f, 0.5f),
		XMFLOAT3(0.0f, 0.0f, 0.0f),
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
		XMFLOAT2(TexSizeX * 3,TexSizeY * 0)
	},
	{//v2
		XMFLOAT3(-0.5f, 0.5f, -0.5f),
		XMFLOAT3(0.0f, 0.0f, 0.0f),
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
		XMFLOAT2(TexSizeX * 0,TexSizeY * 3)
	},

	{//v3
		XMFLOAT3(0.5f, 0.5f, -0.5f),
		XMFLOAT3(0.0f, 0.0f, 0.0f),
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
		XMFLOAT2(TexSizeX * 3,TexSizeY * 3)
	},
	{//v2
		XMFLOAT3(-0.5f, 0.5f, -0.5f),
		XMFLOAT3(0.0f, 0.0f, 0.0f),
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
		XMFLOAT2(TexSizeX * 0,TexSizeY * 3)
	},
	{//v1
		XMFLOAT3(0.5f, 0.5f, 0.5f),
		XMFLOAT3(0.0f, 0.0f, 0.0f),
		XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f),
		XMFLOAT2(TexSizeX * 3,TexSizeY * 0)
	},

	//BOXの前面のポリゴン

	//BOXの底面のポリゴン

	//BOXの背面のポリゴン

	//BOXの右面のポリゴン

	//BOXの左面のポリゴン


};

//=============================================================================
// 初期化処理
//=============================================================================
HRESULT InitPolygon(void)
{
	//テクスチャの読み込み
	TexMetadata		metadata;
	ScratchImage	image;
	LoadFromWICFile(L"asset\\texture\\texture.png", WIC_FLAGS_NONE, &metadata, image);
	CreateShaderResourceView(GetDevice(), image.GetImages(),
		image.GetImageCount(), metadata, &g_Texture);
	assert(g_Texture);

	//BOX用頂点バッファ生成
	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(VERTEX_3D) * NUM_VERTEX;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	GetDevice()->CreateBuffer(&bd, NULL, &g_VertexBuffer);
	//頂点バッファの書き込み先を取得
	D3D11_MAPPED_SUBRESOURCE msr;
	GetDeviceContext()->Map(g_VertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &msr);
	VERTEX_3D* pv = (VERTEX_3D*)msr.pData;
	//頂点データをバッファへ書き込む
	CopyMemory(&pv[0], &Vertex[0], sizeof(VERTEX_3D) * NUM_VERTEX);
	//書き込み完了
	GetDeviceContext()->Unmap(g_VertexBuffer, 0);

	//カメラ管理構造体初期化
	CameraObject.position = XMFLOAT3(0.0f, 1.0f, -5.0f);
	CameraObject.Upvector = XMFLOAT3(0.0f, 1.0f, 0.0f);
	CameraObject.Atposition = XMFLOAT3(0.0f, 0.0f, 0.0f);
	CameraObject.fov = 40.0f;
	CameraObject.nearclip = 0.5f;
	CameraObject.farclip = 1000.0f;



	//BOX管理構造体初期化
	BoxLeft.position = XMFLOAT3(-1.5f, 0.0f, 0.0f);
	BoxLeft.rotate = XMFLOAT3(0.0f, 0.0f, 0.0f);
	BoxLeft.scale = XMFLOAT3(1.0f, 1.0f, 1.0f);





	return S_OK;
}

//=============================================================================
// 終了処理
//=============================================================================
void UninitPolygon(void)
{
	// 頂点バッファの解放
	if (g_VertexBuffer)
	{
		g_VertexBuffer->Release();
		g_VertexBuffer = NULL;
	}
	//テクスチャの解放
	g_Texture->Release();
}

//=============================================================================
// 更新処理
//=============================================================================
void UpdatePolygon(void)
{

	//BOXの操作と回転

	if (Keyboard_IsKeyDown(KK_W))
	{
		BoxLeft.rotate.x += 0.1f;
	}
	if (Keyboard_IsKeyDown(KK_S))
	{
		BoxLeft.rotate.x += -0.1f;
	}
	if (Keyboard_IsKeyDown(KK_D))
	{
		BoxLeft.rotate.y += -0.1f;
	}
	if (Keyboard_IsKeyDown(KK_A))
	{
		BoxLeft.rotate.y += 0.1f;
	}

}

//=============================================================================
// 描画処理
//=============================================================================
void DrawPolygon(void)
{
	//テクスチャを設定する
	GetDeviceContext()->PSSetShaderResources(0, 1, &g_Texture);
	//マトリクス初期化
	SetWorldViewProjection3D();
	//奥行き処理を有効にする
	SetDepthEnable(true);

	//プロジェクション行列セット
	XMMATRIX ProjectionMatrix =
		XMMatrixPerspectiveFovLH(XMConvertToRadians(CameraObject.fov),
			(float)SCREEN_WIDTH / (float)SCREEN_HEIGHT,
			CameraObject.nearclip, CameraObject.farclip
		);
	SetProjectionMatrix(ProjectionMatrix);

	//カメラ行列セット
	XMVECTOR at = XMLoadFloat3(&CameraObject.Atposition);
	XMVECTOR pos = XMLoadFloat3(&CameraObject.position);
	XMVECTOR up = XMLoadFloat3(&CameraObject.Upvector);
	XMMATRIX ViewMatrix = XMMatrixLookAtLH(pos, at, up);
	SetViewMatrix(ViewMatrix);

	//BOXの頂点バッファをセット
	UINT stride = sizeof(VERTEX_3D);
	UINT offset = 0;
	GetDeviceContext()->IASetVertexBuffers(0, 1, &g_VertexBuffer, &stride, &offset);
	//プリミティブトポロジを設定
	GetDeviceContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);


	{
		//BOXの平行移動行列
		XMMATRIX	TranslationMatrix =
			XMMatrixTranslation(BoxLeft.position.x, BoxLeft.position.y, BoxLeft.position.z);

		//BOXの回転行列 角度をラジアンで与える
		XMMATRIX	RotationMatrix = 
			XMMatrixRotationRollPitchYaw(
				XMConvertToRadians(BoxLeft.rotate.x),
				XMConvertToRadians(BoxLeft.rotate.y),
				XMConvertToRadians(BoxLeft.rotate.z)
			);

		//BOXのスケーリング行列
		XMMATRIX	ScalingMatrix = 
			XMMatrixScaling(BoxLeft.scale.x,BoxLeft.scale.y, BoxLeft.scale.z);

		//BOXのワールド行列を作成
		XMMATRIX	WorldMatrix = ScalingMatrix * RotationMatrix * TranslationMatrix;

		//BOXのワールド行列をセット
		SetWorldMatrix(WorldMatrix);

		//BOXのマテリアル設定
		MATERIAL material;
		ZeroMemory(&material, sizeof(material));
		material.Diffuse = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
		SetMaterial(material);

		//BOXのポリゴン描画
		GetDeviceContext()->Draw(NUM_VERTEX, 0);

	}




}


