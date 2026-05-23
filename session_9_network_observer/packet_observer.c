#include <linux/if_ether.h>
#include <linux/atomic.h>
#include <linux/init.h>
#include <linux/ip.h>
#include <linux/jiffies.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/skbuff.h>

static unsigned int sample_every = 128;
module_param(sample_every, uint, 0444);
MODULE_PARM_DESC(sample_every, "Log one packet every N observed packets");

static atomic64_t packet_count = ATOMIC64_INIT(0);
static struct nf_hook_ops hook_ops;

static unsigned int observe_packet(void *priv, struct sk_buff *skb,
				   const struct nf_hook_state *state)
{
	const struct iphdr *iph;
	u64 count;

	if (!skb)
		return NF_ACCEPT;

	if (!pskb_may_pull(skb, sizeof(struct iphdr)))
		return NF_ACCEPT;

	iph = ip_hdr(skb);
	if (!iph || iph->version != 4)
		return NF_ACCEPT;

	count = atomic64_inc_return(&packet_count);
	if (sample_every > 0 && count % sample_every == 0) {
		pr_info_ratelimited("packet_observer: count=%llu proto=%u src=%pI4 dst=%pI4\n",
				    count, iph->protocol, &iph->saddr,
				    &iph->daddr);
	}

	return NF_ACCEPT;
}

static int __init packet_observer_init(void)
{
	if (sample_every == 0)
		return -EINVAL;

	hook_ops.hook = observe_packet;
	hook_ops.pf = NFPROTO_IPV4;
	hook_ops.hooknum = NF_INET_PRE_ROUTING;
	hook_ops.priority = NF_IP_PRI_FIRST;

	pr_info("packet_observer: registering IPv4 observer sample_every=%u\n",
		sample_every);
	return nf_register_net_hook(&init_net, &hook_ops);
}

static void __exit packet_observer_exit(void)
{
	nf_unregister_net_hook(&init_net, &hook_ops);
	pr_info("packet_observer: observed packets=%lld\n",
		atomic64_read(&packet_count));
}

module_init(packet_observer_init);
module_exit(packet_observer_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Kernel Programming Curriculum");
MODULE_DESCRIPTION("Session 9 Netfilter packet observer");
