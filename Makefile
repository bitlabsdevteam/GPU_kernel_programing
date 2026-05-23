.PHONY: verify env-check

verify:
	bash scripts/verify_repository.sh

env-check:
	bash scripts/env_check.sh

