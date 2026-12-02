#pragma once
#include <types.h>

class dScWMap_c {
public:
    /// @todo Fill out this enum.
    enum CourseType_e {
        COURSE_TYPE_NO_STAR_COINS = 2,
        COURSE_TYPE_KINOKO_HOUSE_1UP = 0x80,
        COURSE_TYPE_KINOKO_HOUSE_STAR = 0x200
    };

    static bool IsCourseType(int, int, CourseType_e);
    static void setNextWorldScene(u8 world, u8 sceneNo, u8);

    static u8 getWorldNo() { return m_WorldNo; }

    static dScWMap_c *getInstance() { return m_instance; }

    static dScWMap_c *m_instance;
    static u8 m_WorldNo;
    static u8 m_PrevWorldNo;
    static u8 m_SceneNo;
    static u8 m_PrevSceneNo;
};
