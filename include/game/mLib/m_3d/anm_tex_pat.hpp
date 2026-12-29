#pragma once
#include <game/mLib/m_3d/banm.hpp>
#include <game/mLib/m_3d/bmdl.hpp>
#include <game/mLib/m_3d/fanm.hpp>

namespace m3d {
    class anmTexPat_c : public banm_c {
    public:
        anmTexPat_c() : mpChildren(nullptr) {}
        virtual ~anmTexPat_c();
        virtual void remove() override;
        virtual void play() override;
        virtual banm_c::anmType_e getType() const override { return banm_c::TYPE_ANM_TEX_PAT; };

        static size_t heapCost(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, s32 count, bool calcAligned);
        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, mAllocator_c *allocator, size_t *objSize, s32 count);
        void setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmTexPat anmTexPat, s32 idx, m3d::playMode_e playMode);
        void releaseAnm(s32 idx);
        void play(s32 idx);
        float getFrame(s32 idx) const;
        void setFrame(float frame, s32 idx);
        float getRate(s32 idx) const;
        void setRate(float rate, s32 idx);
        bool isStop(s32 idx) const;
        bool checkFrame(float frame, s32 idx) const;
        void setPlayMode(m3d::playMode_e playMode, s32 idx);
        float getFrameMax(s32 idx) const;
        float getFrameStart(s32 idx) const;

        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, mAllocator_c *allocator, int count) {
            return create(mdl, anmTexPat, allocator, nullptr, count);
        }

        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, mAllocator_c *allocator) {
            return create(mdl, anmTexPat, allocator, 1);
        }

        class child_c : public fanm_c {
        public:
            virtual banm_c::anmType_e getType( void ) const override { return banm_c::TYPE_ANM_TEX_PAT; };
            virtual ~child_c() {}

            static size_t heapCost(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, bool calcAligned);
            bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexPat anmTexPat, mAllocator_c *allocator, size_t *objSize);
            void setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmTexPat anmTexPat, m3d::playMode_e playMode);
            void releaseAnm();
            void setFrmCtrlDefault(nw4r::g3d::ResAnmTexPat &anmTexPat, m3d::playMode_e playMode);
        };

        child_c *mpChildren;
    };
}
