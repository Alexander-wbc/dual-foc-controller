#include "filter.h"

void LowPassFilter_Update(LowPassFilter_t *filter, float input)
{
    filter->input = input;
    filter->output = filter->output + filter->alpha * (filter->input - filter->output);
}
