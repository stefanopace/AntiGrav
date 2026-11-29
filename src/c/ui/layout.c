#include <pebble.h>

#include "../models/unobstructed.h"
#include "layout.h"

Layer *layout_parent_layer(void)
{
    return ag_unobstructed_shifting_layer();
}
