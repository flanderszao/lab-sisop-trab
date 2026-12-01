#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/pid.h>
#include <linux/sched.h>
#include <linux/sched/mm.h>
#include <linux/sched/task.h>

static int pid = -1;
module_param(pid, int, 0444);
MODULE_PARM_DESC(pid, "PID to inspect");

static int __init mm_exp_load(void)
{
	struct pid *pid_ref;
	struct task_struct *task;
	struct mm_struct *mm;
	struct vm_area_struct *vma;
	int count = 0;

	if (pid <= 0)
		return -EINVAL;

	pid_ref = find_get_pid(pid);
	if (!pid_ref)
		return -ESRCH;

	task = get_pid_task(pid_ref, PIDTYPE_PID);
	put_pid(pid_ref);
	if (!task)
		return -ESRCH;

	mm = get_task_mm(task);
	if (!mm) {
		put_task_struct(task);
		return -EINVAL;
	}

	down_read(&mm->mmap_sem);
	pr_info("mem_exp: %s[%d], %d VMAs\n", task->comm, task->pid,
		mm->map_count);
	for (vma = mm->mmap; vma; vma = vma->vm_next)
		pr_info("mem_exp: VMA %d: 0x%lx-0x%lx\n", ++count,
			vma->vm_start, vma->vm_end);
	pr_info("mem_exp: code=0x%lx-0x%lx data=0x%lx-0x%lx stack=0x%lx\n",
		mm->start_code, mm->end_code, mm->start_data, mm->end_data,
		mm->start_stack);
	up_read(&mm->mmap_sem);

	mmput(mm);
	put_task_struct(task);
	return 0;
}

static void __exit mm_exp_unload(void)
{
	pr_info("mem_exp: unloaded\n");
}

module_init(mm_exp_load);
module_exit(mm_exp_unload);

MODULE_AUTHOR("Tutorial 4.2");
MODULE_DESCRIPTION("Read process memory ranges for the Linux 4.13.9 lab VM");
MODULE_LICENSE("GPL");
