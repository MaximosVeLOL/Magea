#ifndef NDEBUG //Development builds only!
#ifndef __DEVELOPER_H__
#define __DEVELOPER_H__

//Things only developers need are in here.

namespace Developer {



	void LoadTool(const char* pDirectory, bool pIsAsset = true);

	void Update();

	class Tool {
	public:
		bool mActive = true;

		virtual void OnLoad() {}
		virtual void Update() {}
		virtual void CleanUp() {}
	};

	void ToggleTools();
}

#endif

#endif