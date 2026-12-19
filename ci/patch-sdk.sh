#!/bin/sh
# release builds drop the runtime's info and warning logs; the bring-up needs them
sed -i 's/lv < Level::Error) return;/lv < Level::Info) return;/' runtime/core/log.cpp
