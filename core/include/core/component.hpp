#ifndef __COMPONENT_H__
#define __COMPONENT_H__


//A component is something that can be used when needed, and unused when not.

class Component {
public:
	virtual void Init(){}
	virtual void Update() {}
	virtual void Destroy() {}

};

#endif