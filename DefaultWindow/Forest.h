#pragma once
#include "Stage.h"
class CForest :
    public CStage
{
private:
    float* m_pClockAngle;
public:
    CForest();
    virtual ~CForest() override;

public:
    virtual void Initialize() override;
    virtual void Update() override;
    virtual void Late_Update() override;
    virtual void Render(HDC _hDC) override;
    virtual void Release() override;
    virtual void Enter() override;
};

