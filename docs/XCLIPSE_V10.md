# V10 - movie timing and submission efficiency

The Android C decoder was not publishing to the C++ movie detection clock, so real decoded cutscenes could still use interpolation. Publish successful pictures independent of scaling. A 1.5 second activity window covers low-frame-rate movie decoding; normal gameplay resumes when decoding stops. Movie flip slots bypass the normal FPS cap, while high-frequency vblank is still limited to 60 Hz during movies. This is not an audio clock rewrite, nor a guarantee of perfect sync when decoding/rendering is too slow.

Combine generated-frame render and AHB blit into one Vulkan submission when generating a frame. Preserve the original frame-ready dependency and fallback flush when a surface is unavailable. Correct the second submit wait stage to cover transfers and compute. Skip redundant full-screen clear for full coverage; retain letterbox clears. Skip redundant NV12 clearing when no column padding exists; preserve replicated edge rows.

Retry interrupted sparse guest-memory discards; zero memory on failed discard rather than reusing stale data. No claim that this solves major page faults. BC6H/BC7 GPU decoder and definitive geometry repair are not implemented here. Device validation is required.
