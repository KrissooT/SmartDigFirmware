#include "Diagnostics.h"

#include "esp_log.h"
#include "esp_heap_caps.h"

namespace SmartDig {
    namespace Diagnostics {

        static constexpr char TAG[] = "Diagnostics";

        void Monitor::logMemoryInfo()
        {
            const size_t freeHeap = heap_caps_get_free_size(MALLOC_CAP_8BIT);
            const size_t minimumFreeHeap = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);

            ESP_LOGI(TAG, "Free heap: %u bytes", static_cast<unsigned int>(freeHeap));
            ESP_LOGI(TAG, "Minimum free heap: %u bytes", static_cast<unsigned int>(minimumFreeHeap));
        }

    }
}