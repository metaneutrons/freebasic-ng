#include "fbc-int/profile.bi"

sub measuredWork()
    print "profile"
end sub

if FBC.ProfileSetFileName("gas64-profile.txt") <> 0 then end 1
measuredWork()
