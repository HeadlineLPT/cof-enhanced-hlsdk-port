// The portable SDK's WAV-directory scanner uses POSIX dirent/unistd APIs.
// CoF:Enhanced on Windows does not build wavfix.cpp; keep the client entry
// point present without touching any Steam sound files.

void FixUnsupportedWavs( void )
{
}
