# SPDX-License-Identifier: Apache-2.0

if(CONFIG_OUR_DRIVER)
  target_sources(app PRIVATE our_driver.c)
  # Lets the app use #include <our_driver.h>
  target_include_directories(app PRIVATE include)
  if(CONFIG_SHELL)
    target_sources(app PRIVATE our_driver_shell.c)
  endif()
endif()
