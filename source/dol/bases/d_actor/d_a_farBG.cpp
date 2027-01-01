#include <game/bases/d_a_farBG.hpp>
#include <game/SMachine/m_allocator_dummy_heap.hpp>
#include <game/common/d_bg.hpp>
#include <game/common/d_bg_lib.hpp>
#include <game/common/d_capture_mng.hpp>
#include <game/SFramework/f_profile_name.hpp>
#include <game/SFramework/f_manager.hpp>
#include <game/common/d_res_mng.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/common/d_bg_parameter.hpp>
#include <game/common/d_game_com.hpp>
#include <game/SComponent/c_math.hpp>
#include <game/common/d_audio.hpp>
#include <constants/sound_list.h>
#include <game/common/d_actor/d_actor_manager.hpp>

daFarBG_HIO_c::daFarBG_HIO_c() :
    m_00(1.0f), m_04(1.0f), m_08(1.0f),
    m_0c(0.0f), m_10(0.0f), m_14(1.0f),
    m_18(0), m_19(0), m_1a(0), m_1b(0), m_1c(0), m_1d(0), m_1e(0),
    mShouldHideModel(false), m_20(0), m_21(0),
    mShouldNotSetCullingInfo(false), m_23(0),
    m_24(-1), m_26(0), m_27(0), m_28(0), m_29(0),
    m_2c(0), m_30(0),
    m_34(nw4r::ut::Color(0xFF, 0xC8, 0x96, 0)), // #FFC896
    m_38(nw4r::ut::Color(0x05, 0x3C, 0x32, 0)), // #053C32
    m_3c(0), m_3d(0), m_3e(0) {
    for (int i = 0; i < (int) ARRAY_SIZE(m_3f); i++) {
        m_3f[i] = 1;
    }
}

float l_TestScale = 1.0f;
float l_offsetZ = 0.1f;
float l_scaleXY = 1.0f;

float daFarBG_c::c_PIC_WIDTH = l_TestScale * 480.0f;
float daFarBG_c::c_PIC_WIDTH_HALF = c_PIC_WIDTH / 2.0f;
float daFarBG_c::c_PIC_HEIGHT = l_TestScale * 256.0f;
float daFarBG_c::c_PIC_HEIGHT_HALF = c_PIC_HEIGHT / 2.0f;

daFarBG_HIO_c daFarBG_c::m_HIO[2];

ACTOR_PROFILE(FAR_BG, daFarBG_c, 0);

int daFarBG_c::create() {
    c_PIC_WIDTH = 720.0f;
    c_PIC_HEIGHT = 768.0f;
    c_PIC_WIDTH_HALF = c_PIC_WIDTH / 2.0f;
    c_PIC_HEIGHT_HALF = c_PIC_HEIGHT / 2.0f;

    if (!initialize()) {
        return FAILED;
    }

    mAllocator.createFrmHeapToCurrent(-1, mHeap::g_gameHeaps[mHeap::GAME_HEAP_DEFAULT], nullptr, 32, mHeap::OPT_NONE);
    CreateHeap();
    mAllocator.adjustFrmHeapRestoreCurrent();

    CalcScale();
    CalcScrollBG();
    mExecStopMask = 0;

    return SUCCEEDED;
}

int daFarBG_c::execute() {
    UpdateAnim();
    CalcScale();
    CalcScrollBG();
    CalcBasePosAndMtx();
    ReserveModel();
    effectExecute();

    return SUCCEEDED;
}

int daFarBG_c::draw() {
    InitFrustum();

    for (int i = 0; i < (int) ARRAY_SIZE(mpBackgrounds); i++) {
        for (int j = 0; j < (int) ARRAY_SIZE(mpBackgrounds[0]); j++) {
            entryModel(mpBackgrounds[i][j]);
        }
    }

    if ((mpStaticBackground != nullptr) && (mpStaticBackground->mIsEnabled)) {
        entryModel(mpStaticBackground);
    }

    return SUCCEEDED;
}

int daFarBG_c::doDelete() {
    if (mAllocator.mpHeap != mAllocatorDummyHeap_c::getInstance()) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 9; j++) {
                if (mpBackgrounds[i][j]->mModel != nullptr) {
                    mpBackgrounds[i][j]->mModel->remove();

                    if (mpBackgrounds[i][j]->mAnmChr != nullptr) {
                        mpBackgrounds[i][j]->mAnmChr->remove();
                    }

                    if (mpBackgrounds[i][j]->mAnmClr != nullptr) {
                        mpBackgrounds[i][j]->mAnmClr->remove();
                    }

                    if (mpBackgrounds[i][j]->mAnmSrt != nullptr) {
                        mpBackgrounds[i][j]->mAnmSrt->remove();
                    }
                }
            }
        }

        if (mpStaticBackground != nullptr) {
            if (mpStaticBackground->mModel != nullptr) {
                mpStaticBackground->mModel->remove();

                if (mpStaticBackground->mAnmChr != nullptr) {
                    mpStaticBackground->mAnmChr->remove();
                }

                if (mpStaticBackground->mAnmClr != nullptr) {
                    mpStaticBackground->mAnmClr->remove();
                }

                if (mpStaticBackground->mAnmSrt != nullptr) {
                    mpStaticBackground->mAnmSrt->remove();
                }
            }
        }

        mAllocator.destroyHeap();
    }

    return SUCCEEDED;
}

bool daFarBG_c::entryModel(mdlData_t *model) {
    if (!model->mIsEnabled) {
        return false;
    }

    nw4r::math::MTX34 mtx;

    model->mModel->getLocalMtx(&mtx);

    if (!m_HIO[mIsBgB].mShouldNotSetCullingInfo) {
        SetCullingInfo(*model->mModel);
    }

    if (!m_HIO[mIsBgB].mShouldHideModel) {
        model->mModel->entry();
    }

    return true;
}

bool daFarBG_c::initialize() {
    mIsBgB = mParam & 0xF;

    SetBgDataP();
    mRepeatType = GetRepeatType(
        GetMyBgDataP()->mFile1, GetMyBgDataP()->mFile2, GetMyBgDataP()->mFile3
    );

    if (mRepeatType == REPEAT_0) {
        return false;
    }

    RepeatType_e other_repeat = GetRepeatType(
        GetOtherBgDataP()->mFile1, GetOtherBgDataP()->mFile2, GetOtherBgDataP()->mFile3
    );

    if (other_repeat == REPEAT_0) {
        if (mIsBgB == 0) {
            mpBgEntries[1] = nullptr;
        } else {
            mpBgEntries[0] = nullptr;
        }
    }

    mOffset.x = GetMyBgDataP()->mXOffset;
    mOffset.y = GetMyBgDataP()->mYOffset;

    dActor_c *bg_center = (dActor_c *) fManager_c::searchBaseByProfName(fProf::BG_CENTER, nullptr);

    if (bg_center != nullptr) {
        mCenterXPos = bg_center->mPos.x;
        u32 mode = bg_center->mParam & 0xF;

        switch (mode) {
            case 0:
                mCenterMode = 0;
                break;
            case 1:
                mCenterMode = 1;
                break;
            case 2:
                mCenterMode = 2;
                break;
        }
    } else {
        mCenterMode = 2;
        mCenterXPos = 0.0f;
    }

    if (!checkResource()) {
        return false;
    }

    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mBgScroll = 0.0f;
    m_4ec = 0.0f;
    m_4f0 = 0.0f;
    m_62c = 0;
    m_5f4[0] = 0xFFFF;
    m_5f4[1] = 0xFFFF;

    for (int i = 0; i < 100; i++) {
        m_658[i] = cM::rndInt(1 << 16);
    }

    return true;
}

void *daFarBG_c::GetRes(unsigned short bg_id, char *arcName, char *resPath, char *out_arcName) {
    dResMng_c *inst = dResMng_c::m_instance;

    if (mIsBgB == 0) {
        sprintf(arcName, "bgA_%04X", bg_id);
        sprintf(resPath, "g3d/bgA_%04X.brres", bg_id);
        sprintf(out_arcName, "bgA_%04X", bg_id);
    } else if (mIsBgB == 1) {
        sprintf(arcName, "bgB_%04X", bg_id);
        sprintf(resPath, "g3d/bgB_%04X.brres", bg_id);
        sprintf(out_arcName, "bgB_%04X", bg_id);
    }

    return inst->getRes(arcName, resPath);
}

void daFarBG_c::CreateModel(unsigned short bg_id, daFarBG_c::mdlData_t *mdl_data, bool c) {
    char effectName[16];
    char arcName[64];
    char resPath[64];
    char arcName_out[64];

    void *resData = GetRes(bg_id, arcName, resPath, arcName_out);
    nw4r::g3d::ResFile res(resData);
    nw4r::g3d::ResMdl resMdl = res.GetResMdl(arcName_out);

    if (dBgLib::checkCurrentCourse(1, 0x2a, 1)) {
        d3d::SetResTevColorAll(resMdl, GX_TEVREG0, m_HIO[mIsBgB].m_34);
        d3d::SetResTevColorAll(resMdl, GX_TEVREG1, m_HIO[mIsBgB].m_38);
    }

    nw4r::g3d::ResAnmChr resAnmChr = res.GetResAnmChr(resPath);
    nw4r::g3d::ResAnmClr resAnmClr = res.GetResAnmClr(resPath);

    mdl_data->mModel = new m3d::mdl_c();
    mdl_data->mModel->create(resMdl, &mAllocator, 0x60, 1, nullptr);

    for (int i = 0; i < resMdl.GetResNodeNumEntries(); i++) {
        if (!memcmp(resMdl.GetResNode(i).GetName(), "Trans_", 6)) {
            mdl_data->mIsTranslation = true;
            break;
        }
    }

    resAnmChr = res.GetResAnmChr(arcName_out);
    if (resAnmChr.IsValid()) {
        mdl_data->mAnmChr = new m3d::anmChr_c();
        mdl_data->mAnmChr->create(resMdl, resAnmChr, &mAllocator, nullptr);
        mdl_data->mModel->setAnm(*mdl_data->mAnmChr);

        if (resAnmChr.GetAnmPolicy() == nw4r::g3d::ANM_POLICY_ONETIME) {
            mdl_data->mAnmChr->setRate(0.0f);
            mdl_data->mAnmChr->mPlayMode = 1;
            mdl_data->m_11 = true;

            int j = 0;
            for (u32 i = 0; i < resMdl.GetResMatNumEntries(); i++) {
                nw4r::g3d::ResNode resNode = resMdl.GetResNode(i);

                const char *name = resNode.GetName();

                snprintf(effectName, sizeof(effectName), "Effect0%d_", j + 1);

                if (strstr(name, effectName)) {
                    m_5f4[j] = i;
                    j++;
                }
            }
        } else {
            mdl_data->mAnmChr->setRate(1.0f);
            mdl_data->mAnmChr->mPlayMode = 0;
        }
    }

    if (c) {
        nw4r::g3d::ResAnmTexSrt resAnmTexSrt = res.GetResAnmTexSrt(arcName_out);
        if (resAnmTexSrt.IsValid()) {
            mdl_data->mAnmSrt = new m3d::anmTexSrt_c();
            mdl_data->mAnmSrt->create(resMdl, resAnmTexSrt, &mAllocator, nullptr, 1);

            if (m_62c != 0) {
                mdl_data->mAnmSrt->setFrameStart(0.0f, 0);
                mdl_data->mAnmSrt->setRate(0.0f, 0);
                mdl_data->mAnmSrt->setPlayMode(m3d::FORWARD_ONCE, 0);
            } else {
                mdl_data->mAnmSrt->setPlayMode(m3d::FORWARD_LOOP, 0);
            }

            mdl_data->mModel->setAnm(*mdl_data->mAnmSrt);
        }

        resAnmClr = res.GetResAnmClr(arcName_out);
        if (resAnmClr.IsValid()) {
            mdl_data->mAnmClr = new m3d::anmMatClr_c();
            mdl_data->mAnmClr->create(resMdl, resAnmClr, &mAllocator, nullptr, 1);
            mdl_data->mAnmClr->setPlayMode(m3d::FORWARD_LOOP, 0);
            mdl_data->mModel->setAnm(*mdl_data->mAnmClr);
        }
    }

    if (dCaptureMng::GetDofType() == 0) {
        if (mIsBgB == 0) {
            mdl_data->mModel->setPriorityDraw(0x15, 1);
        } else {
            mdl_data->mModel->setPriorityDraw(0x13, 0);
        }
    } else {
        if (mIsBgB == 0) {
            mdl_data->mModel->setPriorityDraw(0xF, -1);
        } else {
            mdl_data->mModel->setPriorityDraw(0xE, -1);
        }
    }

    mdl_data->mModel->setScale(mScale);
    dActor_c::setSoftLight_Map(*mdl_data->mModel);
    mdl_data->mModel->setCallback(&mCallback);
}


daFarBG_c::RepeatType_e daFarBG_c::GetRepeatType(u16 idA, u16 idB, u16 idC) {
    if (((idA == 0) && (idC == 0)) || (idB == 0)) {
        return REPEAT_0;
    }
    if ((idA == idB) && (idB == idC)) {
        return REPEAT_5;
    }
    if ((idA == idB) && (idB != idC) && (idC != 0)) {
        return REPEAT_1;
    }
    if ((idB == idC) && (idA != idB) && (idA != 0)) {
        return REPEAT_2;
    }
    if ((idC == 0) && (idA != idB) && (idA != 0)) {
        return REPEAT_3;
    }
    if ((idA == 0) && (idC != idB) && (idC != 0)) {
        return REPEAT_4;
    }
    if ((idA == idC) && (idA != 0) && (idC != 0)) {
        return REPEAT_6;
    }
    if ((idA != 0) && (idB != 0) && (idC != 0)) {
        return REPEAT_7;
    }

    return REPEAT_0;
}

void daFarBG_c::SetBgDataP() {
    mpBgEntries[0] = dBgLib::GetCurrentBgDataP(0);
    mpBgEntries[1] = dBgLib::GetCurrentBgDataP(1);
}

float daFarBG_c::GetHScrollSpdRatio(int arg) {
    sBgData *bg_data;

    if (arg == 0) {
        bg_data = GetMyBgDataP();
    } else {
        bg_data = GetOtherBgDataP();
    }

    u16 rate = bg_data->mXScrollRate;
    if (rate == 0xFFFF) {
        rate = 0;
    }

    return l_speed_ratiodt[rate];
}

float daFarBG_c::GetVScrollSpdRatio(int arg) {
    sBgData *bg_data;

    if (arg == 0) {
        bg_data = GetMyBgDataP();
    } else {
        bg_data = GetOtherBgDataP();
    }

    u16 rate = bg_data->mYScrollRate;
    if (rate == 0xFFFF) {
        rate = 0;
    }

    return l_speed_ratiodt[rate];
}

float daFarBG_c::GetScrollBaseY() {
    dBg_c *bg = dBg_c::m_bg_p;

    float ret = 0.0f;

    switch (mRepeatType) {
        case REPEAT_1:
            return bg->mZoneBottom;
        case REPEAT_2:
            return bg->mZoneTop;
        case REPEAT_3:
            return bg->mZoneTop;
        case REPEAT_4:
            return bg->mZoneBottom;
        case REPEAT_5:
            return bg->mZoneBottom;
        case REPEAT_6:
            return bg->mZoneBottom;
        case REPEAT_7:
            return bg->mZoneBottom;
        default:
            return ret;
    }
}

daFarBG_c::ScrollBaseType_e daFarBG_c::GetScrollBaseType() {
    switch (mRepeatType) {
        case REPEAT_1:
        case REPEAT_4:
        case REPEAT_5:
        case REPEAT_6:
            return SCROLL_0;
        case REPEAT_2:
        case REPEAT_3:
            return SCROLL_1;
        case REPEAT_7:
            return SCROLL_2;
        default:
            break;
    }

    return SCROLL_0;
}

float daFarBG_c::GetModelBasePosX(int a, int b, float c) {
    float ret = 0.0f;

    switch ((int) mCenterMode) {
        case 0:
            ret = mCenterXPos + c * (float) (a - (b / 2));
            break;
        case 1:
            ret = mCenterXPos - c * (float) ((int) (b - 1U) - a);
            break;
        case 2:
            ret = mCenterXPos + (float) (a - 1) * c;
            break;
    }

    switch ((int) mCenterMode) {
        case 0:
            m_5f8 = (b / 2);
            break;
        case 1:
            m_5f8 = (b - 1);
            break;
        case 2:
            m_5f8 = 0;
            break;
    }

    return ret;
}

void daFarBG_c::fn_80116E60(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    for (int currY = y - 1; currY >= 0; currY--) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            curr->m_0.y = GetScrollBaseY() + (y - 1 - currY) * height + (height * 0.5f - 256.0f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (y - 1 - currY + currX) * l_offsetZ;

            if (currY == y - 1) {
                curr->m_c = 2;
            } else {
                curr->m_c = 1;
            }
        }
    }
}

void daFarBG_c::fn_80117030(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    for (int currY = 0; currY < y; currY++) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            curr->m_0.y = GetScrollBaseY() - currY * height + (256.0f - height * 0.5f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (currX + currY) * l_offsetZ;

            if (currY == 0) {
                curr->m_c = 0;
            } else {
                curr->m_c = 1;
            }
        }
    }
}

void daFarBG_c::fn_801171F0(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    y = 2;
    for (int currY = 0; currY < y; currY++) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            curr->m_0.y = GetScrollBaseY() - currY * height + (256.0f - height * 0.5f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (currX + currY) * l_offsetZ;

            if (currY == 0) {
                curr->m_c = 0;
            } else {
                curr->m_c = 1;
            }
        }
    }
}
void daFarBG_c::fn_801173A0(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    y = 2;
    for (int currY = y - 1; currY >= 0; currY--) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            int tmp = y - 1 - currY;
            curr->m_0.y = GetScrollBaseY() + tmp * height + (height * 0.5f - 256.0f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (y - 1 - currY + currX) * l_offsetZ;

            if (currY == y - 1) {
                curr->m_c = 2;
            } else {
                curr->m_c = 1;
            }
        }
    }
}
void daFarBG_c::fn_80117550(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    for (int currY = y - 1; currY >= 0; currY--) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            curr->m_0.y = GetScrollBaseY() + (-currY - 2 + y) * height + (height * 0.5f - 256.0f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (y - 1 - currY + currX) * l_offsetZ;

            curr->m_c = 1;
        }
    }
}

void daFarBG_c::fn_80117710(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    int row = 0;
    for (int currY = y - 1; currY >= 0; currY--, row++) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            curr->m_0.x = GetModelBasePosX(currX, x, width);
            curr->m_0.y = GetScrollBaseY() + (y - 2 - currY) * height + (height * 0.5f - 256.0f);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }
            curr->m_0.z -= (y - 1 - currY + currX) * l_offsetZ;

            if (row % 2 == 1) {
                curr->m_c = 1;
            } else {
                curr->m_c = 0;
            }
        }
    }
}

void daFarBG_c::fn_801178F0(int x, int y) {
    float width = c_PIC_WIDTH * mScale.x;
    float height = c_PIC_HEIGHT * mScale.y;

    float halfHeight = 0.5f * height;
    float yOffset = GetScrollBaseY() + mOffset.y + halfHeight;

    float tmp = yOffset;
    while (tmp < 0.0f) {
        tmp += c_PIC_HEIGHT;
    }

    yOffset -= mOffset.y;

    int mid = (y - 1) / 2;
    int row = 0;
    for (int currY = y - 1; currY >= 0; currY--, row++) {
        for (int currX = 0; currX < x; currX++) {
            bgData_t *curr = mpBgData + currX + currY * 66;

            if (currY == mid) {
                curr->m_c = 1;
                curr->m_0.y = yOffset;
            } else if (currY > mid) {
                curr->m_c = 2;
                curr->m_0.y = yOffset - height * (currY - mid);
            } else {
                curr->m_c = 0;
                curr->m_0.y = yOffset + height * (mid - currY);
            }

            curr->m_0.x = GetModelBasePosX(currX, x, width);

            if (mIsBgB == 0) {
                curr->m_0.z = -7000.0f;
            } else {
                curr->m_0.z = -8000.0f;
            }

            if (currY == mid) {
                curr->m_0.z -= l_offsetZ * currX;
            } else {
                curr->m_0.z -= l_offsetZ * (currX + 1);
            }
        }
    }
}

bool daFarBG_c::GetModelNumXY(int &a, int &b) {
    float w = dBg_c::m_bg_p->getZoneRight() - dBg_c::m_bg_p->getZoneLeft();
    float h = dBg_c::m_bg_p->getZoneTop() - dBg_c::m_bg_p->getZoneBottom();

    int x = w / daFarBG_c::c_PIC_WIDTH;
    int y = h / daFarBG_c::c_PIC_HEIGHT;

    if (x == 0) {
        x = 1;
    }
    if (y == 0) {
        y = 1;
    }

    if (x % 2 == 0) {
        x++;
    }
    if (y % 2 == 0) {
        y++;
    }

    a = x + 2;
    b = y + 2;

    return true;
}


void daFarBG_c::InitBgData() {
    mpBgData = (bgData_t *) new bgData_t[66][34];

    bgData_t *curr = mpBgData;
    for (u16 y = 0; y < 34; y++) {
        for (u16 x = 0; x < 66; x++) {
            if (mIsBgB == 0) {
                curr->m_0.set(0.0f, 0.0f, -7000.0f);
            } else if (mIsBgB == 1) {
                curr->m_0.set(0.0f, 0.0f, -8000.0f);
            }
            curr->m_c = 9;

            curr++;
        }
    }

    CalcModelBasePos();
}


void daFarBG_c::SetScrollFlag(int idx, nw4r::g3d::ResMdl mdl) {
    for (int i = 0; i < mdl.GetResNodeNumEntries(); i++) {
        const char *name = mdl.GetResNode(i).GetName();

        if (memcmp(name, "Scroll", 6)) {
            continue;
        }

        switch (name[6]) {
            case 'A':
                m_5e8[idx] |= 1;
                m_5eb |= 1;
                break;
            case 'B':
                m_5e8[idx] |= 2;
                m_5eb |= 2;
                break;
            case 'C':
                m_5e8[idx] |= 4;
                m_5eb |= 4;
                break;
            case 'D':
                m_5e8[idx] |= 8;
                m_5eb |= 8;
                break;
            case 'E':
                m_5e8[idx] |= 16;
                m_5eb |= 16;
                break;
            case 'F':
                m_5e8[idx] |= 32;
                m_5eb |= 32;
                break;
        }
    }
}

void daFarBG_c::CreateHeap() {
    InitBgData();
    m_5e4 = 0;

    for (int i = 0; i < (int) ARRAY_SIZE(mpBackgrounds); i++) {
        for (int j = 0; j < (int) ARRAY_SIZE(mpBackgrounds[0]); j++) {
            daFarBG_c::mdlData_t *mdl_data = new daFarBG_c::mdlData_t();
            mpBackgrounds[i][j] = mdl_data;
            mdl_data->mModel = nullptr;
            bool b3 = j == 0;
            mpBackgrounds[i][j]->mAnmChr = nullptr;
            mpBackgrounds[i][j]->mAnmClr = nullptr;
            mpBackgrounds[i][j]->mAnmSrt = nullptr;
            mpBackgrounds[i][j]->mIsTranslation = false;
            mpBackgrounds[i][j]->m_11 = false;
            mpBackgrounds[i][j]->m_12[0] = 0;
            mpBackgrounds[i][j]->m_12[1] = 0;
            mpBackgrounds[i][j]->mIsEnabled = false;

            switch (i) {
                case 0: {
                    sBgData *bgdata = GetMyBgDataP();
                    CreateModel(bgdata->mFile1, mpBackgrounds[i][j], b3);
                    break;
                }
                case 1: {
                    sBgData *bgdata = GetMyBgDataP();
                    CreateModel(bgdata->mFile2, mpBackgrounds[i][j], b3);
                    break;
                }
                case 2: {
                    sBgData *bgdata = GetMyBgDataP();
                    CreateModel(bgdata->mFile3, mpBackgrounds[i][j], b3);
                    break;
                }
            }
        }

        SetScrollFlag(i, mpBackgrounds[i][0]->mModel->getResMdl());
    }

    if (dBgLib::checkCurrentCourse(1, 1, 1)) {
        mStaticBGIdx = 1;
    } else {
        mStaticBGIdx = 3;
    }

    if (mStaticBGIdx != 3) {
        mpStaticBackground = new daFarBG_c::mdlData_t();
        mpStaticBackground->mModel = nullptr;
        mpStaticBackground->mAnmChr = nullptr;
        mpStaticBackground->mAnmClr = nullptr;
        mpStaticBackground->mAnmSrt = nullptr;
        mpStaticBackground->mIsTranslation = false;
        mpStaticBackground->m_11 = false;
        mpStaticBackground->m_12[0] = 0;
        mpStaticBackground->m_12[1] = 0;
        mpStaticBackground->mIsEnabled = false;
        CreateModel(0x0104, mpStaticBackground, true);
    } else {
        mpStaticBackground = nullptr;
    }

    if (mpStaticBackground != nullptr) {
        SetScrollFlag(mStaticBGIdx, mpStaticBackground->mModel->getResMdl());
    }

    for (int i = 0; i < 6; i++) {
        if (m_5eb & (1 << i)) {
            m_5e4++;
        }
    }

    m_438[0].y = 0.0f;
    m_438[0].x = 0.0f;
    m_438[1].y = 0.0f;
    m_438[1].x = 0.0f;
    m_438[2].y = 0.0f;
    m_438[2].x = 0.0f;
    m_438[3].y = 0.0f;
    m_438[3].x = 0.0f;
    m_438[4].y = 0.0f;
    m_438[4].x = 0.0f;
    m_438[5].y = 0.0f;
    m_438[5].x = 0.0f;

    float f9 = GetHScrollSpdRatio(0);
    float f10 = GetVScrollSpdRatio(0);

    m_438[0].x = f9;
    m_438[0].y = f10;

    sBgData *other = GetOtherBgDataP();
    if (other == nullptr) {
        for (int i = 1; i < m_5e4; i++) {
            m_438[i].x = f9;
            m_438[i].y = f10;
        }
    } else {
        float f11 = std::fabs((f9 - GetHScrollSpdRatio(1)) / (float) m_5e4);
        float f12 = std::fabs((f10 - GetVScrollSpdRatio(1)) / (float) m_5e4);

        if ((m_438[0].x - f11 * (float) m_5e4 <= 0.0f) || (m_438[0].y - f12 * (float) (int) m_5e4 <= 0.0f)) {
            f11 = (m_438[0].x * 0.5f) / (float) m_5e4;
            f12 = (m_438[0].y * 0.5f) / (float) m_5e4;
        }

        int i7 = 0;
        u32 u5 = 0;
        for (int i6 = 3; i6 != 0; i6--) {
            for (int j = 0; j < 2; j++, u5++) {
                if (m_5eb & (1 << u5)) {
                    m_438[u5].x = f9 - f11 * (float) i7;
                    m_438[u5].y = f10 - f12 * (float) i7;
                    i7++;
                } else {
                    m_438[u5].y = 0.0f;
                    m_438[u5].x = 0.0f;
                }
            }
        }
    }
}


void daFarBG_c::CalcScale() {
    nw4r::math::MTX44 mtx;
    m3d::getCamera(0).GetProjectionMtx(&mtx);

    m_48c.x = 1.0f / mtx._00 * 0.0048935167f;
    m_48c.y = 1.0f / mtx._11 * 0.0089285718f;

    float zoom = GetZoomMagnif();

    mScale.x = m_48c.x - (m_48c.x - 1.0f) * zoom;
    mScale.y = m_48c.y - (m_48c.y - 1.0f) * zoom;
}

void daFarBG_c::CalcScrollBG() {
    dBgParameter_c *bg_param = dBgParameter_c::ms_Instance_p;
    dBg_c *bg_c = dBg_c::m_bg_p;
    mVec2_c screen_center = GetScreenCenterPos();
    mVec3_c zero = mVec3_c::Zero;

    switch (dScStage_c::m_loopType) {
        case 2: {
            float f1 = bg_c->mLoopOffset;
            float f2 = bg_param->mPos.x - bg_c->mPrevScreenLeft;

            if (f2 < -f1 * 0.9f) {
                f2 += f1;
            } else if (f2 > f1 * 0.9f) {
                f2 -= f1;
            }

            if (!dGameCom::isGameStop(dGameCom::GAME_STOP_ANY) && !(dActor_c::mExecStop & 0xF)) {
                mBgScroll += f2;
            }

            zero.x = mBgScroll;
            break;
        }
        case 0:
        case 1:
            if (isZero(mCenterXPos)) {
                zero.x = screen_center.x - bg_c->getZoneLeft();
            } else {
                zero.x = screen_center.x - mCenterXPos;
            }
            break;
    }

    switch (GetScrollBaseType()) {
        case SCROLL_0:
            zero.y = (screen_center.y - bg_param->ySize() / 2.0f) - GetScrollBaseY();
            break;
        case SCROLL_1:
            zero.y = (screen_center.y + bg_param->ySize() / 2.0f) - GetScrollBaseY();
            break;
        case SCROLL_2:
            zero.y = screen_center.y - GetScrollBaseY();
            break;
    }

    for (int i = 0; i < 6; i++) {
        m_498[i].x = zero.x * mScale.x * m_438[i].x;
        m_498[i].y = zero.y * mScale.y * m_438[i].y;
        m_498[i].z = 0.0f;

        switch (dScStage_c::m_loopType) {
            case 2: {
                while (std::fabs(m_498[i].x) > c_PIC_WIDTH + 100.0f) {
                    if (m_498[i].x > 0.0f) {
                        m_498[i].x -= c_PIC_WIDTH;
                    } else {
                        m_498[i].x += c_PIC_WIDTH;
                    }
                }
                break;
            }
        }
    }
}

void daFarBG_c::InitFrustum() {
    mMtx_c mtx;

    float f1 = 0.5f * dBgParameter_c::ms_Instance_p->ySize();
    float neg_f1 = -f1;
    float f2 = 0.5f * -dBgParameter_c::ms_Instance_p->xSize();
    float neg_f2 = -f2;
    float f3 = 1.0f;
    float f4 = 20000.0f;

    m3d::getCamera(0).GetCameraMtx(&mtx);

    mFrustum.set(f1, neg_f1, f2, neg_f2, f3, f4, mtx, true);
}

void daFarBG_c::SetCullingInfo(m3d::smdl_c &model) {
    mAABB_c aabb;
    mAABB_c volume;

    nw4r::g3d::ResMdl resMdl = model.getResMdl();

    for (unsigned long i = 0; i < resMdl.GetResNodeNumEntries(); i++) {
        nw4r::g3d::ResNode resNode = resMdl.GetResNode(i);

        volume.min = resNode.GetVolumeMin();
        volume.max = resNode.GetVolumeMax();

        if (volume.min == volume.max) {
            continue;
        }

        nw4r::g3d::ScnMdl *mdl = nw4r::g3d::ScnMdl::DynamicCast<nw4r::g3d::ScnMdl>(model.getScn());

        nw4r::math::MTX34 *nodeMtx = mdl->GetWldMtxArray();
        nodeMtx += resNode.GetMtxID();
        aabb.Set(&volume, nodeMtx);

        if (mFrustum.intersectAABB(&aabb)) {
            d3d::setNodeVisibility(&model, i, 1);
        } else {
            d3d::setNodeVisibility(&model, i, 0);
        }
    }
}

mVec3_c daFarBG_c::GetScrollDiff(int idx) {
    return m_498[0] - m_498[idx];
}

void daFarBG_c::nodeCallback_c::timingB(unsigned long nodeIdx, nw4r::g3d::WorldMtxManip *b, nw4r::g3d::ResMdl resMdl) {
    nw4r::g3d::ResNode resNode = resMdl.GetResNode(nodeIdx);
    mMtx_c mtx;

    const char *rotateName = resNode.GetName();
    if (!memcmp(rotateName, "Rotate", 6)) {
        b->GetMatrix(&mtx);

        float centerX = dBgParameter_c::ms_Instance_p->xStart() + dBgParameter_c::ms_Instance_p->xSize() * 0.5f;
        float halfWidth = dBgParameter_c::ms_Instance_p->xSize() * 0.5f;

        mVec3_c pos;
        pos = mtx.getTranslation2();

        float f5 = 5000.0f;
        float f4 = 0.0f;
        if (nodeIdx < 100) {
            if (pos.x < centerX) {
                f4 = -((centerX - pos.x) / halfWidth);
            } else {
                f4 = (pos.x - centerX) / halfWidth;
            }
        }

        switch (rotateName[6]) {
            case '0':
                f5 = 2000.0f;
                break;
            case '1':
                f5 = 3000.0f;
                break;
            case '2':
                f5 = 4000.0f;
                break;
            case '3':
                // [Why is this case empty? Maybe they accidentally commented out the assignment?]
                // f5 = 5000.0f;
                break;
            case '4':
                f5 = 6000.0f;
                break;
            case '5':
                f5 = 7000.0f;
                break;
            case '6':
                f5 = 8000.0f;
                break;
            case '7':
                f5 = 9000.0f;
                break;
            case '8':
                f5 = 10000.0f;
                break;
            case '9':
                f5 = 11000.0f;
                break;
        }

        mtx.YrotM(f4 * f5);
        b->SetMatrix(mtx);
        return;
    }

    const char *scrollName = resNode.GetName();
    if (!memcmp(scrollName, "Scroll", 6)) {
        b->GetMatrix(&mtx);

        mVec3_c scroll(0.0f, 0.0f, 0.0f);
        switch (rotateName[6]) { // [Bug: this should probably be scrollName[6], not rotateName[6]]
            case 'A':
                scroll = mpParent->GetScrollDiff(0);
                break;
            case 'B':
                scroll = mpParent->GetScrollDiff(1);
                break;
            case 'C':
                scroll = mpParent->GetScrollDiff(2);
                break;
            case 'D':
                scroll = mpParent->GetScrollDiff(3);
                break;
            case 'E':
                scroll = mpParent->GetScrollDiff(4);
                break;
            case 'F':
                scroll = mpParent->GetScrollDiff(5);
                break;
        }

        mtx.trans(scroll.x, scroll.y, 0.0f);

        mMtx_c mtx2;
        b->GetMatrix(&mtx2);
        mtx.concat(mtx2);
        b->SetMatrix(mtx);
    }
}


sBgData *daFarBG_c::GetMyBgDataP() {
    return mpBgEntries[mIsBgB];
}

sBgData *daFarBG_c::GetOtherBgDataP() {
    if (mIsBgB == 0) {
        return mpBgEntries[1];
    } else {
        return mpBgEntries[0];
    }
}

void daFarBG_c::UpdateAnim() {
    if (!dGameCom::isGameStop(dGameCom::GAME_STOP_ANY) && !(dActor_c::mExecStop & 0xF)) {
        u32 r31 = 0;
        u32 r30 = 0;

        if (dActorMng_c::m_instance->mStartVolcanoEruptions != 0) {
            r31 = 1;
        }

        if (m_62d != 0) {
            m_62d = 0;
            r30 = 1;
        }

        if (m_HIO[mIsBgB].m_20 == 0) {
            for (int i = 0; i < (int) ARRAY_SIZE(mpBackgrounds); i++) {
                for (int j = 0; j < (int) ARRAY_SIZE(mpBackgrounds[0]); j++) {
                    if (mpBackgrounds[i][j]->mModel != nullptr) {
                        if (r31 && (mpBackgrounds[i][j]->mAnmChr != nullptr)) {
                            mpBackgrounds[i][j]->mAnmChr->setFrame(0.0f);
                            mpBackgrounds[i][j]->mAnmChr->setRate(1.0f);
                        }

                        if (m_62c) {
                            m3d::anmTexSrt_c *anmSrt = mpBackgrounds[i][j]->mAnmSrt;
                            if (anmSrt != nullptr) {
                                if (r30) {
                                    m_638 = m_630;
                                }

                                if (m_634 >= 0.0f) {
                                    if (m_638 + m_634 >= anmSrt->getFrameMax(0)) {
                                        m_638 = anmSrt->getFrameMax(0);
                                    } else {
                                        m_638 = m_638 + m_634;
                                    }
                                } else {
                                    if (m_638 + m_634 >= 0.0f) {
                                        m_638 = m_638 + m_634;
                                    } else {
                                        m_638 = 0.0f;
                                    }
                                }

                                anmSrt->setFrame(m_638, 0);
                            }
                        }

                        mpBackgrounds[i][j]->mModel->play();
                    }

                    if ((m_62c == 0) && (mpBackgrounds[i][j]->mAnmSrt != nullptr)) {
                        mpBackgrounds[i][j]->mAnmSrt->play();
                    }

                    if (mpBackgrounds[i][j]->mAnmClr != nullptr) {
                        mpBackgrounds[i][j]->mAnmClr->play();
                    }
                }
            }
        }

        if (mpStaticBackground != nullptr) {
            if (mpStaticBackground->mModel) {
                mpStaticBackground->mModel->play();
            }

            if (mpStaticBackground->mAnmSrt) {
                mpStaticBackground->mAnmSrt->play();
            }

            if (mpStaticBackground->mAnmClr) {
                mpStaticBackground->mAnmClr->play();
            }
        }
    }
}

bool daFarBG_c::checkResource() {
    char arcName[3][64];
    char resPath[64];
    char fullArcName[64];

    sBgData *bg_data = GetMyBgDataP();

    bool ret = true;

    void *file1 = GetRes(bg_data->mFile1, arcName[0], resPath, fullArcName);
    void *file2 = GetRes(bg_data->mFile2, arcName[1], resPath, fullArcName);
    void *file3 = GetRes(bg_data->mFile3, arcName[2], resPath, fullArcName);

    if ((bg_data->mFile1 != 0) && (file1 == nullptr)) {
        ret = false;
    }
    if ((bg_data->mFile2 != 0) && (file2 == nullptr)) {
        ret = false;
    }
    if ((bg_data->mFile3 != 0) && (file3 == nullptr)) {
        ret = false;
    }

    return ret;
}

mVec2_c daFarBG_c::GetScreenCenterPos() {
    dBgParameter_c *bgParam = dBgParameter_c::ms_Instance_p;

    mVec2_c ret;
    ret.x = bgParam->xStart() + (bgParam->xSize() / 2.0f);
    ret.y = bgParam->yStart() - (bgParam->ySize() / 2.0f);

    return ret;
}

bool daFarBG_c::mdlData_t::createKazanEffect(mVec3_c param_2, int i) {
    m_12[i] = mFollowEffects[i].createEffect("Wm_bg_volcano", 0, &param_2, nullptr, nullptr);
    return m_12[i];
}

bool daFarBG_c::mdlData_t::updateKazanEffect(mVec3_c param_2, int i) {
    m_12[i] = mFollowEffects[i].follow(&param_2, nullptr, nullptr);
    return m_12[i];
}

bool daFarBG_c::GetModelNodePos(m3d::mdl_c &mdl, s32 idx, mVec3_c &vec) {
    return mdl.getNodeWorldMtxMultVecZero(idx, vec);
}

void daFarBG_c::effectExecute() {
    if (dGameCom::isGameStop(dGameCom::GAME_STOP_ANY) || (dActor_c::mExecStop & 0xF)) {
        return;
    }

    bool r26 = false;
    if (mIsBgB == 1) {
        return;
    }

    if (dActorMng_c::m_instance->mStartVolcanoEruptions != 0) {
        dActorMng_c::m_instance->mStartVolcanoEruptions = 0;
        r26 = true;
    }

    mVec2_c local_90 = GetScreenCenterPos();
    mVec3_c local_58;
    mVec3_c local_64(local_90, 0.0f);
    mVec3_c local_70;
    float f1 = 1e6f;

    for (int i = 0; i < (int) ARRAY_SIZE(mpBackgrounds); i++) {
        for (int j = 0; j < (int) ARRAY_SIZE(mpBackgrounds[0]); j++) {
            m3d::mdl_c *model = mpBackgrounds[i][j]->mModel;
            if ((model != nullptr) && mpBackgrounds[i][j]->m_11 && mpBackgrounds[i][j]->mIsEnabled) {
                for (int k = 0; k < (int) ARRAY_SIZE(mpBackgrounds[i][j]->m_12); k++) {
                    if (r26) {
                        GetModelNodePos(*model, m_5f4[k], local_58);
                        mpBackgrounds[i][j]->createKazanEffect(local_58, k);

                        local_70.x = local_58.x - local_90.x;
                        local_70.y = local_58.y - local_90.y;
                        local_70.z = 0.0f;

                        if (local_70.LenSq() < f1) {
                            f1 = local_70.LenSq();
                            local_64 = local_58;
                        }
                    } else if (mpBackgrounds[i][j]->m_12[k] != 0) {
                        GetModelNodePos(*model, m_5f4[k], local_58);
                        mpBackgrounds[i][j]->updateKazanEffect(local_58, k);
                    }
                }
            }
        }
    }

    if (r26) {
        dAudio::g_pSndObjMap->startSound(SE_OBJ_KAZAN_ERUPTION, local_64, 0);
    }
}

void daFarBG_c::CalcBasePosAndMtx() {
    dBgParameter_c *bg_param = dBgParameter_c::ms_Instance_p;

    bgData_t *cur = mpBgData;
    for (u16 i = 0; i < 66 * 34; i++) {
        if (cur->m_c != 9 && m_5f8 == i % 66) {
            m_5fa = i / 66;
            break;
        }
        cur++;
    }

    float f1 = cur->m_0.x + mOffset.x;
    float f2 = cur->m_0.y + mOffset.y;
    float zoomMagnif = GetZoomMagnif();
    bool zero = isZero(zoomMagnif);
    mVec3_c local_534 = GetCameraPos();
    float f9 = bg_param->ySize();

    if (zero) {
        m_5fc.trans(mVec3_c(local_534));
        m_5fc.concat(mMtx_c::createTrans(-m_498[0].x, -m_498[0].y, 0.0f));
        m_5fc.concat(mMtx_c::createScale(mScale.x, mScale.y, 1.0f));
        m_5fc.concat(mMtx_c::createTrans(0.0f, -GetScrollBaseY(), 0.0f));

        if (GetScrollBaseType() == SCROLL_1) {
            m_5fc.concat(mMtx_c::createTrans(0.0f, f9, 0.0f));
        }

        m_5fc.concat(mMtx_c::createTrans(mVec3_c(-local_534)));
        m_5fc.concat(mMtx_c::createTrans(0.0f, local_534.y, local_534.z));
        m_5fc.concat(mMtx_c::createTrans(f1, f2, 0.0f));
    } else {
        local_534.x -= mCenterXPos;
        local_534.z = 0.0f;
        local_534.y -= bg_param->ySize() * 0.5f;

        if (mCenterMode != 0) {
            m_5fc.trans(mVec3_c(local_534));
            m_5fc.concat(mMtx_c::createTrans(0.0f, -GetScrollBaseY(), 0.0f));

            if (GetScrollBaseType() == SCROLL_1) {
                m_5fc.concat(mMtx_c::createTrans(0.0f, f9, 0.0f));
            }

            m_5fc.concat(mMtx_c::createTrans(-m_498[0].x, -m_498[0].y, 0.0f));

            m_5fc.concat(mMtx_c::createTrans(0.0f, GetScrollBaseY(), 0.0f));
            m_5fc.concat(mMtx_c::createScale(mScale.x, mScale.y, 1.0f));
            m_5fc.concat(mMtx_c::createTrans(0.0f, -GetScrollBaseY(), 0.0f));

            m_5fc.concat(mMtx_c::createTrans(mVec3_c(-local_534)));
            m_5fc.concat(mMtx_c::createTrans(mVec3_c(local_534)));
            m_5fc.concat(mMtx_c::createTrans(f1, f2, 0.0f));
        } else {
            m_5fc.trans(mVec3_c(local_534));
            m_5fc.concat(mMtx_c::createTrans(0.0f, -GetScrollBaseY(), 0.0f));

            if (GetScrollBaseType() == SCROLL_1) {
                m_5fc.concat(mMtx_c::createTrans(0.0f, f9, 0.0f));
            }

            m_5fc.concat(mMtx_c::createTrans(-m_498[0].x, -m_498[0].y, 0.0f));
            m_5fc.concat(mMtx_c::createTrans(f1, 0.0f, 0.0f));

            m_5fc.concat(mMtx_c::createTrans(0.0f, GetScrollBaseY(), 0.0f));
            m_5fc.concat(mMtx_c::createScale(mScale.x, mScale.y, 1.0f));
            m_5fc.concat(mMtx_c::createTrans(0.0f, -GetScrollBaseY(), 0.0f));

            m_5fc.concat(mMtx_c::createTrans(mVec3_c(-local_534)));
            m_5fc.concat(mMtx_c::createTrans(mVec3_c(local_534)));
            m_5fc.concat(mMtx_c::createTrans(0.0f, f2, 0.0f));
        }
    }
}

void daFarBG_c::ReserveModel() {
    for (int i = 0; i < (int) ARRAY_SIZE(mpBackgrounds); i++) {
        for (int j = 0; j < (int) ARRAY_SIZE(mpBackgrounds[0]); j++) {
            mpBackgrounds[i][j]->mIsEnabled = false;
        }
    }

    if (mpStaticBackground != nullptr) {
        mpStaticBackground->mIsEnabled = false;
    }

    dBgParameter_c *bgParam = dBgParameter_c::ms_Instance_p;

    mMtx_c local_c0;
    Vec local_100;
    Vec local_10c;

    local_100.x = bgParam->xStart();
    local_100.y = bgParam->yStart() - bgParam->ySize();
    local_100.z = 0.0f;
    local_10c.x = local_100.x + bgParam->xSize();
    local_10c.y = bgParam->yStart();
    local_10c.z = 0.0f;

    Vec local_118;
    Vec local_124;
    int local_130[3] = { 0, 0, 0 };

    float tmp = 8.0f;

    mdlData_t *model;
    daFarBG_c::bgData_t *bg = mpBgData;
    bool b3;
    for (u16 y = 0; y < 34; y++) {
        for (u16 x = 0; x < 66; x++, bg++) {
            float someScale = 1.0000012f;

            int u7 = bg->m_c;
            if (u7 == 9) {
                continue;
            }

            b3 = false;
            model = mpBackgrounds[u7][0];
            if ((u7 == mStaticBGIdx) && (x == 1)) {
                model = mpStaticBackground;
            }

            local_c0 = m_5fc;
            local_c0.m[0][3] += (x - m_5f8) * c_PIC_WIDTH * mScale.x;
            local_c0.m[1][3] -= (y - m_5fa) * c_PIC_HEIGHT * mScale.y;

            for (int u6 = 0; u6 < 6; u6++) {
                if ((m_5e8[u7] & (1 << u6)) != 0) {
                    float f2 = local_c0.m[0][3] + GetScrollDiff(u6).x;
                    float f3 = local_c0.m[1][3] + GetScrollDiff(u6).y;

                    local_118.x = f2 - mScale.x * c_PIC_WIDTH_HALF;
                    local_118.y = f3 - mScale.x * c_PIC_HEIGHT_HALF;
                    local_124.x = f2 + mScale.x * c_PIC_WIDTH_HALF;
                    local_124.y = f3 + mScale.x * c_PIC_HEIGHT_HALF;

                    if (model->mAnmChr != nullptr) {
                        local_118.x -= mScale.x * c_PIC_WIDTH;
                    }
                    if (model->mIsTranslation) {
                        // why not use c_PIC_WIDTH_HALF?
                        local_118.x -= mScale.x * c_PIC_WIDTH * 0.5f;
                    }

                    if (dGameCom::isCrossSquare(local_118, local_124, local_100, local_10c, 8.0f)) {
                        b3 = true;
                        break;
                    }
                }
            }

            if (b3) {
                if (model == mpStaticBackground) {
                    mpStaticBackground->mIsEnabled = true;
                } else {
                    if (local_130[u7] < 9) {
                        mpBackgrounds[u7][local_130[u7]]->mIsEnabled = true;
                        model = mpBackgrounds[u7][local_130[u7]];
                        local_130[u7]++;
                    } else {
                        b3 = false;
                    }
                }
            }

            if (b3) {
                local_c0.m[2][3] = bg->m_0.z;
                local_c0.concat(mMtx_c::createScale(someScale, someScale, 1.0f));
                model->mModel->setLocalMtx(&local_c0);
                float scale = l_TestScale * l_scaleXY;
                model->mModel->setScale(scale, scale, scale);
                model->mModel->calc(false);
            }
        }
    }
}


mVec3_c daFarBG_c::GetCameraPos() {
    dBgParameter_c *bg_param = dBgParameter_c::ms_Instance_p;
    mVec3_c ret;

    if (isZero(GetZoomMagnif())) {
        /// [actually unreachable - GetZoomMagnif() never returns a value < 0.25f]
        ret.x = bg_param->xStart();
        ret.y = bg_param->yEnd();
        ret.z = 0.0f;
    } else {
        ret = dScStage_c::getCamera(0)->mCenterPos;
    }
    return ret;
}

float daFarBG_c::GetZoomMagnif() {
    static const float l_zoom_magnif_table[] = {
        1.0f, 0.75f, 0.5f, 0.25f
    };

    u16 idx = GetMyBgDataP()->mScale;
    if (idx >= ARRAY_SIZE(l_zoom_magnif_table)) {
        idx = 0;
    }

    return l_zoom_magnif_table[idx];
}

void daFarBG_c::CalcModelBasePos() {
    int num_x, num_y;
    GetModelNumXY(num_x, num_y);

    switch (mRepeatType) {
        case REPEAT_1:
            fn_80116E60(num_x, num_y);
            break;
        case REPEAT_2:
            fn_80117030(num_x, num_y);
            break;
        case REPEAT_3:
            fn_801171F0(num_x, num_y);
            break;
        case REPEAT_4:
            fn_801173A0(num_x, num_y);
            break;
        case REPEAT_5:
            fn_80117550(num_x, num_y);
            break;
        case REPEAT_6:
            fn_80117710(num_x, num_y);
            break;
        case REPEAT_7:
            fn_801178F0(num_x, num_y);
            break;
    }
}
