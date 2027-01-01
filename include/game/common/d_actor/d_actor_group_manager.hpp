#pragma once

#include <game/common/d_course_data.hpp>

class dActorGroupIdMng_c {
public:
    void groupId_entry(ActorInitDat_s *data, int groupID, u8 file, u32 idx);

    static dActorGroupIdMng_c *m_instance;
};
