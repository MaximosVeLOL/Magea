#ifndef __DEV_TOOL_H__
#define __DEV_TOOL_H__

namespace Developer {
	class Tool {
	public:
		//When the tool is going to be used
		virtual void Load() {}

		virtual void Update() {}

		virtual void Render() {}
	};
}

#endif