/*
 * SSTF (Shortest Seek Time First) I/O Elevator Scheduler
 * Implementation for Linux Kernel 4.13
 *
 * Laboratório de Sistemas Operacionais - PUCRS
 */
#include <linux/blkdev.h>
#include <linux/elevator.h>
#include <linux/bio.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>

struct sstf_data {
	struct list_head queue;
	sector_t head_pos;
};

static void sstf_merged_requests(struct request_queue *q, struct request *rq,
				 struct request *next)
{
	list_del_init(&next->queuelist);
}

/*
 * Dispatch the request with the shortest seek distance from current head position
 */
static int sstf_dispatch(struct request_queue *q, int force)
{
	struct sstf_data *sd = q->elevator->elevator_data;
	struct request *rq = NULL, *best_rq = NULL;
	sector_t min_distance = (sector_t)-1;

	if (list_empty(&sd->queue))
		return 0;

	/* Find request with minimum seek distance to current head position */
	list_for_each_entry(rq, &sd->queue, queuelist) {
		sector_t req_pos = blk_rq_pos(rq);
		sector_t distance;

		if (req_pos >= sd->head_pos)
			distance = req_pos - sd->head_pos;
		else
			distance = sd->head_pos - req_pos;

		if (distance < min_distance) {
			min_distance = distance;
			best_rq = rq;
		}
	}

	if (best_rq) {
		sector_t prev_head = sd->head_pos;
		sector_t target_sector = blk_rq_pos(best_rq);
		char direction = (rq_data_dir(best_rq) == READ) ? 'R' : 'W';

		/* Update head position to end of dispatched request */
		sd->head_pos = target_sector + blk_rq_sectors(best_rq);

		list_del_init(&best_rq->queuelist);
		elv_dispatch_sort(q, best_rq);

		/* Print format from professor's skeleton */
		printk(KERN_EMERG "[SSTF] dsp %c %llu\n", direction, (unsigned long long)target_sector);
		printk(KERN_INFO "[SSTF] DISPATCH: Sector=%llu (Head: %llu -> Seek Distance: %llu -> New Head: %llu)\n",
		       (unsigned long long)target_sector,
		       (unsigned long long)prev_head,
		       (unsigned long long)min_distance,
		       (unsigned long long)sd->head_pos);

		return 1;
	}

	return 0;
}

static void sstf_add_request(struct request_queue *q, struct request *rq)
{
	struct sstf_data *sd = q->elevator->elevator_data;
	char direction = (rq_data_dir(rq) == READ) ? 'R' : 'W';

	list_add_tail(&rq->queuelist, &sd->queue);

	/* Print format from professor's skeleton */
	printk(KERN_EMERG "[SSTF] add %c %llu\n", direction, (unsigned long long)blk_rq_pos(rq));
	printk(KERN_INFO "[SSTF] ADD_REQUEST: Sector=%llu, Count=%u sectors\n",
	       (unsigned long long)blk_rq_pos(rq),
	       blk_rq_sectors(rq));
}

static struct request *
sstf_former_request(struct request_queue *q, struct request *rq)
{
	struct sstf_data *sd = q->elevator->elevator_data;

	if (rq->queuelist.prev == &sd->queue)
		return NULL;
	return list_prev_entry(rq, queuelist);
}

static struct request *
sstf_latter_request(struct request_queue *q, struct request *rq)
{
	struct sstf_data *sd = q->elevator->elevator_data;

	if (rq->queuelist.next == &sd->queue)
		return NULL;
	return list_next_entry(rq, queuelist);
}

static int sstf_init_queue(struct request_queue *q, struct elevator_type *e)
{
	struct sstf_data *sd;
	struct elevator_queue *eq;

	eq = elevator_alloc(q, e);
	if (!eq)
		return -ENOMEM;

	sd = kmalloc_node(sizeof(*sd), GFP_KERNEL, q->node);
	if (!sd) {
		kobject_put(&eq->kobj);
		return -ENOMEM;
	}
	eq->elevator_data = sd;

	INIT_LIST_HEAD(&sd->queue);
	sd->head_pos = 0;

	spin_lock_irq(q->queue_lock);
	q->elevator = eq;
	spin_unlock_irq(q->queue_lock);

	printk(KERN_INFO "[SSTF] Initialized SSTF Elevator (initial head_pos = 0)\n");

	return 0;
}

static void sstf_exit_queue(struct elevator_queue *e)
{
	struct sstf_data *sd = e->elevator_data;

	BUG_ON(!list_empty(&sd->queue));
	kfree(sd);
	printk(KERN_INFO "[SSTF] Exited SSTF Elevator\n");
}

static struct elevator_type elevator_sstf = {
	.ops.sq = {
		.elevator_merge_req_fn		= sstf_merged_requests,
		.elevator_dispatch_fn		= sstf_dispatch,
		.elevator_add_req_fn		= sstf_add_request,
		.elevator_former_req_fn		= sstf_former_request,
		.elevator_latter_req_fn		= sstf_latter_request,
		.elevator_init_fn		= sstf_init_queue,
		.elevator_exit_fn		= sstf_exit_queue,
	},
	.elevator_name = "sstf",
	.elevator_owner = THIS_MODULE,
};

static int __init sstf_init(void)
{
	return elv_register(&elevator_sstf);
}

static void __exit sstf_exit(void)
{
	elv_unregister(&elevator_sstf);
}

module_init(sstf_init);
module_exit(sstf_exit);

MODULE_AUTHOR("Diego Fraga de Mello");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Shortest Seek Time First (SSTF) IO Scheduler");

