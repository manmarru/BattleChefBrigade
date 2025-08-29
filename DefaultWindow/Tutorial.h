#pragma once
#include "Stage.h"
class CTutorial :
    public CStage
{
private:
    float* m_pClockAngle;
public:
    CTutorial();
    virtual ~CTutorial() override;

public:
    virtual void Initialize() override;
    virtual void Enter();
    virtual void Update() override;
    virtual void Late_Update() override;
    virtual void Render(HDC _hDC) override;
    virtual void Release() override;

};

