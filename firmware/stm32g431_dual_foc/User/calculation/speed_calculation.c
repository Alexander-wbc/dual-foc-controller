#include "speed_calculation.h"

void Speed_Calculation(MotorSpeedLoop_t *p)
{
    int16_t delta_theta;
    delta_theta = p->theta_m - p->theta_m_post;
    // ¿¼ÂÇÔ½½ç
    if(delta_theta > (p->theta_m_max / 2))
        delta_theta -= p->theta_m_max;
    else if(delta_theta < -(p->theta_m_max / 2))
        delta_theta += p->theta_m_max;
    p->speed = (float)delta_theta / p->dt;
    p->theta_m_post = p->theta_m;
}
