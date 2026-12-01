#pragma once

#ifndef SIEGE_LAB_FIXED_TIMESTEP_H_
#define SIEGE_LAB_FIXED_TIMESTEP_H_

// Manages fixed physics steps independently of the rendering frame rate.

namespace siege_lab
{
    class FixedTimestep
    {
    private:
        static constexpr double kFixedDt = 1.0 / 60.0;

        double m_accumulator = 0.0;

    public:
        template<typename Func>
        void Update(double _frame_dt, Func _step)
        {
        }
    };
}

#endif  // SIEGE_LAB_FIXED_TIMESTEP_H_