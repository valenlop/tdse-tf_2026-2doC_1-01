/*
 * Copyright (c) 2026 Fernandez Luna, Felipe Mateo - Lopez Ruvira, Valentin - Yashnyk, Kira.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * @author : Fernandez Luna, Felipe Mateo - Lopez Ruvira, Valentin - Yashnyk, Kira
 *           (basado en el template TdSE de Juan Manuel Cruz <jcruz@fi.uba.ar>)
 */

/********************** inclusions *******************************************/
/* Project includes */
#include "main.h"

/* Demo includes */
#include "logger.h"
#include "dwt.h"

/* Application & Tasks includes */
#include "board.h"
#include "app.h"
#include "task_signaling_attribute.h"

/********************** macros and definitions *******************************/
#define EMPTY			(255ul)
#define QUEUE_LENGTH	(16ul)

typedef struct
{
	task_signaling_ev_t	event;
	int32_t		value;
} event_task_signaling_item_t;

typedef struct
{
	uint32_t	head;
	uint32_t	tail;
	uint32_t	count;
	event_task_signaling_item_t	queue[QUEUE_LENGTH];
} event_task_signaling_queue_t;

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/
event_task_signaling_queue_t event_task_signaling_queue;

/********************** external data declaration ****************************/

/********************** external functions definition ************************/
void init_event_task_signaling(void)
{
	uint32_t i;

	event_task_signaling_queue.head = 0;
	event_task_signaling_queue.tail = 0;
	event_task_signaling_queue.count = 0;

	for (i = 0; i < QUEUE_LENGTH; i++)
	{
		event_task_signaling_queue.queue[i].event = (task_signaling_ev_t)EMPTY;
		event_task_signaling_queue.queue[i].value = 0;
	}
}

void put_event_task_signaling(task_signaling_ev_t event, int32_t value)
{
	/* Queue full: the event is discarded */
	if (QUEUE_LENGTH <= event_task_signaling_queue.count)
		return;

	event_task_signaling_queue.count++;
	event_task_signaling_queue.queue[event_task_signaling_queue.head].event = event;
	event_task_signaling_queue.queue[event_task_signaling_queue.head].value = value;
	event_task_signaling_queue.head++;

	if (QUEUE_LENGTH == event_task_signaling_queue.head)
		event_task_signaling_queue.head = 0;
}

task_signaling_ev_t get_event_task_signaling(int32_t *p_value)
{
	task_signaling_ev_t event;

	event_task_signaling_queue.count--;
	event = event_task_signaling_queue.queue[event_task_signaling_queue.tail].event;
	if (NULL != p_value)
		*p_value = event_task_signaling_queue.queue[event_task_signaling_queue.tail].value;
	event_task_signaling_queue.tail++;

	if (QUEUE_LENGTH == event_task_signaling_queue.tail)
		event_task_signaling_queue.tail = 0;

	return event;
}

bool any_event_task_signaling(void)
{
	return (0 < event_task_signaling_queue.count);
}

/********************** end of file ******************************************/
