#pragma once

namespace ArabicEnabler {
    // Checks MW2012_ModMenu.ini [Language] EnableArabic and, if enabled,
    // patches NFS13.exe to use language 14 (ar_sa) and redirects missing
    // \AR\ speech/audio paths to \EN_US\ before the engine initializes.
    void ApplyOnStartup();
    bool IsApplied();
}
