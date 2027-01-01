#pragma once

class PauseManager_c {
public:
    void setPauseEnable(bool enable);

    static PauseManager_c *m_instance;
};
