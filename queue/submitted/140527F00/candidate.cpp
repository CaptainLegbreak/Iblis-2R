struct Renderer_140527F00
{
	virtual void Slot000();
};

struct Scene_140527F00
{
	char pad00[0x10];
	Renderer_140527F00* pRenderer;   // +0x10
	void* pTarget;                   // +0x18
};

struct Game_140527F00
{
	char pad0000[0x2DB8];
	Scene_140527F00* pScene;   // +0x2DB8
	char pad2DC0[0xC128];
	int nState;                // +0xEEE8
};

Game_140527F00* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the game object, which this function uses

typedef void (*RenderFunc_140527F00)(Renderer_140527F00* pRenderer, void* pTarget);

// 0x0000000140527F00
bool sub_0000000140527F00()
{
	Game_140527F00* pGame = sub_000000014085BA30();
	Scene_140527F00* pScene = pGame->pScene;
	Renderer_140527F00* pRenderer = pScene->pRenderer;
	RenderFunc_140527F00 pfnRender = (*reinterpret_cast<RenderFunc_140527F00**>(pRenderer))[0x3E8 / 8];
	pfnRender(pRenderer, pScene->pTarget);
	pGame->nState = 1;
	return true;
}
