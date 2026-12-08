# V9 initial candidate

- Interpolation interval extended from 110 to 200 ms (5 FPS lower bound). Existing FIFO and busy-fence guard retained; no new precise midpoint pacing yet.
- Android HUD separates real and generated received frames using the high bit of the opaque frame token, echoed on release. These are received frames, not compositor-confirmed display counts. Both APK and native library must be updated together.
- Optional existing AMD FSR1 EASU path enabled in Android launcher, off by default, restart required. Lower guest resolution must be selected separately. RCAS remains disabled on Android. Experimental, no device validation.
- CPU BC fallback batches small multilayer mip uploads (8 MiB bound), preserving existing decoder and layer layout. BC6H/BC7 GPU implementation remains outstanding.
- No claimed native paging fix, general queue architecture rewrite, or definitive geometry/animation fix. Existing safeguards and AOT ABI retained. Test FG and FSR independently; neither guarantees higher real FPS.
