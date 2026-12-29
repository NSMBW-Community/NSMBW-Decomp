#pragma once
#include <game/mLib/m_3d/banm.hpp>
#include <game/mLib/m_3d/bmdl.hpp>
#include <game/mLib/m_3d/fanm.hpp>

namespace m3d {
    class anmTexSrt_c : public banm_c {
    public:
        anmTexSrt_c() : mpChildren(nullptr) {}
        virtual ~anmTexSrt_c();
        virtual void remove() override;
        virtual void play() override;
        virtual banm_c::anmType_e getType( void ) const override { return TYPE_ANM_TEX_SRT; };

        static size_t heapCost(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, s32 count, bool calcAligned);
        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, mAllocator_c *allocator, size_t *objSize, s32 count);
        void setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, s32 idx, m3d::playMode_e playMode);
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
        void setFrameStart(float frame, s32 idx);

        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, mAllocator_c *allocator, int count) {
            return create(mdl, anmTexSrt, allocator, nullptr, count);
        }

        bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, mAllocator_c *allocator) {
            return create(mdl, anmTexSrt, allocator, 1);
        }

        class child_c : public fanm_c {
        public:
            virtual banm_c::anmType_e getType( void ) const override { return TYPE_ANM_TEX_SRT; };
            virtual ~child_c() {}

            static size_t heapCost(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, bool calcAligned);
            bool create(nw4r::g3d::ResMdl mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, mAllocator_c *allocator, size_t *objSize);
            void setAnm(m3d::bmdl_c &mdl, nw4r::g3d::ResAnmTexSrt anmTexSrt, m3d::playMode_e playMode);
            void releaseAnm();
            void setFrmCtrlDefault(nw4r::g3d::ResAnmTexSrt &anmTexSrt, m3d::playMode_e playMode);
        };

        child_c *mpChildren;
    };
}
