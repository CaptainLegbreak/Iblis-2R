struct Renderer_1404B9620
{
	virtual void Slot000();
};

struct Scene_1404B9620
{
	char pad00[0x10];
	Renderer_1404B9620* pRenderer;   // +0x10
	void* pTarget;                   // +0x18
};

struct Game_1404B9620
{
	char pad0000[0x2DB8];
	Scene_1404B9620* pScene;   // +0x2DB8
	char pad2DC0[0xC128];
	int nState;                // +0xEEE8
};

Game_1404B9620* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs returns the game object, which this function uses

typedef void (*RenderFunc_1404B9620)(Renderer_1404B9620* pRenderer, void* pTarget);

// 0x00000001404B9620
bool sub_00000001404B9620()
{
	Game_1404B9620* pGame = sub_00000001407EA880();
	Scene_1404B9620* pScene = pGame->pScene;
	Renderer_1404B9620* pRenderer = pScene->pRenderer;
	RenderFunc_1404B9620 pfnRender = (*reinterpret_cast<RenderFunc_1404B9620**>(pRenderer))[0x3E8 / 8];
	pfnRender(pRenderer, pScene->pTarget);
	pGame->nState = 1;
	return true;
}
