#pragma once

/**
 * @brief A templated data holder class for HIO-adjustable values.
 * @ingroup smachine
 * @tparam T The class that contains the global data struct.
 * Create a typedef of this class with the desired struct to enable quick access to the adjustable data.
 */
template <typename T>
class mADJValue_c {
public:
    static const T m_member;
};

#define SET_GLOBAL_DATA(type) typedef mADJValue_c<type> Adj
#define GLOBAL_DATA Adj::m_member
#define ADJ(type) mADJValue_c<type>::m_member
