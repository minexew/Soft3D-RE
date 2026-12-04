if(NOT DEFINED SEVEN_DAYS OR NOT DEFINED WORK_DIR OR NOT DEFINED RESOURCE_ARCHIVE)
    message(FATAL_ERROR "Missing movie application test arguments")
endif()

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}/host")
set(MOVIE "${WORK_DIR}/capture.s3m")
set(TRACE "${WORK_DIR}/capture.trace")
set(REPLAY_FILES "${WORK_DIR}/replay-files")

execute_process(
    COMMAND "${SEVEN_DAYS}" --new-game --frames 8 --renderer software --no-audio
        --orientation landscape --resources "${RESOURCE_ARCHIVE}"
        --record "${MOVIE}" --trace "${TRACE}"
    WORKING_DIRECTORY "${WORK_DIR}/host"
    RESULT_VARIABLE RECORD_RESULT
    OUTPUT_VARIABLE RECORD_OUTPUT
    ERROR_VARIABLE RECORD_ERROR
)
if(NOT RECORD_RESULT EQUAL 0)
    message(FATAL_ERROR "Recording failed (${RECORD_RESULT}):\n${RECORD_OUTPUT}\n${RECORD_ERROR}")
endif()
if(NOT RECORD_OUTPUT MATCHES "Recording finished:.*\\(8 frames\\)")
    message(FATAL_ERROR "Missing recording termination:\n${RECORD_OUTPUT}")
endif()
if(NOT RECORD_OUTPUT MATCHES "New game: day [0-9]+, map [-0-9]+, progress [-0-9]+")
    message(FATAL_ERROR "Missing recorded final scene:\n${RECORD_OUTPUT}")
endif()
set(RECORDED_SCENE "${CMAKE_MATCH_0}")

execute_process(
    COMMAND "${SEVEN_DAYS}" --play "${MOVIE}" --frames 9 --renderer software --no-audio
        --orientation landscape --resources "${RESOURCE_ARCHIVE}"
        --fast-forward-to-end --replay-directory "${REPLAY_FILES}"
    WORKING_DIRECTORY "${WORK_DIR}/host"
    RESULT_VARIABLE REPLAY_RESULT
    OUTPUT_VARIABLE REPLAY_OUTPUT
    ERROR_VARIABLE REPLAY_ERROR
)
if(NOT REPLAY_RESULT EQUAL 0)
    message(FATAL_ERROR "Replay failed (${REPLAY_RESULT}):\n${REPLAY_OUTPUT}\n${REPLAY_ERROR}")
endif()
if(NOT REPLAY_OUTPUT MATCHES "Replay finished:.*at frame 8; manual control, engine still running")
    message(FATAL_ERROR "Missing clean replay/manual-control transition:\n${REPLAY_OUTPUT}")
endif()
string(FIND "${REPLAY_OUTPUT}" "${RECORDED_SCENE}" SCENE_INDEX)
if(SCENE_INDEX EQUAL -1)
    message(FATAL_ERROR "Replay scene differs from recording (${RECORDED_SCENE}):\n${REPLAY_OUTPUT}")
endif()
foreach(REQUIRED_FILE "${MOVIE}" "${TRACE}" "${REPLAY_FILES}/config.sdt")
    if(NOT EXISTS "${REQUIRED_FILE}")
        message(FATAL_ERROR "Missing movie test artifact: ${REQUIRED_FILE}")
    endif()
endforeach()
foreach(HOST_PERSISTENCE config.sdt slot1.sav slot2.sav slot3.sav spt)
    if(EXISTS "${WORK_DIR}/host/${HOST_PERSISTENCE}")
        message(FATAL_ERROR "Replay touched host persistence: ${HOST_PERSISTENCE}")
    endif()
endforeach()
file(READ "${TRACE}" TRACE_CONTENT)
if(NOT TRACE_CONTENT MATCHES "frame\t0\tbegin" OR NOT TRACE_CONTENT MATCHES "scene\t")
    message(FATAL_ERROR "Application trace lacks frame/scene events")
endif()
message(STATUS "Application movie record/replay and persistence isolation passed")
