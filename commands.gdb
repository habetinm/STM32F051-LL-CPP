define print_tasks
    set $i = 0
    while $i < $arg0
        printf "pri: %d, pri_cnt: %d, cnt: %d\n", task_array[$i].priority, task_array[$i].pri_cnt, task_array[$i].cnt
        set $i = $i + 1
    end
end

define print_tasks_for
    print ({ int i; for (i = 0; i < 14; i++) printf("pri: %d, pri_cnt: %d, cnt: %d\n", task_array[i].priority, task_array[i].pri_cnt, task_array[i].cnt); })
end
